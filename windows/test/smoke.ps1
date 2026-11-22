# Smoke test for the Windows build: starts ircd.exe with a minimal
# configuration and exercises registration, channels, OPER, QUIT and many
# parallel connections over the loopback interface.
param(
  [Parameter(Mandatory = $true)][string]$Exe,
  [Parameter(Mandatory = $true)][string]$Generator,
  [string]$WorkDir = (Join-Path $env:TEMP 'fish-ircd-smoke'),
  [int]$Port = 17601
)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force $WorkDir | Out-Null

$hash256 = & $Generator -m sha256 oper
if ($LASTEXITCODE -ne 0 -or $hash256 -notmatch '^Crypted Pass: (.+)$') {
  throw 'Could not generate SHA-256 operator password'
}
$hash256 = $Matches[1]
$hash512 = & $Generator -m sha512 oper
if ($LASTEXITCODE -ne 0 -or $hash512 -notmatch '^Crypted Pass: (.+)$') {
  throw 'Could not generate SHA-512 operator password'
}
$hash512 = $Matches[1]

@"
General { name = "irc.example.net"; vhost = "127.0.0.1"; description = "Windows smoke test"; numeric = 1; };
Admin { Location = "Smoke"; Location = "Test server"; Contact = "root@localhost"; };
Class { name = "Local"; pingfreq = 1 minutes 30 seconds; sendq = 160000; maxlinks = 100; };
Client { ip = "127.*"; class = "Local"; };
Operator { local = no; class = "Local"; host = "*@127.*"; password = "`$PLAIN`$oper"; name = "oper"; };
Operator { local = no; class = "Local"; host = "*@127.*"; password = "$hash256"; name = "oper256"; };
Operator { local = no; class = "Local"; host = "*@127.*"; password = "$hash512"; name = "oper512"; };
Port { port = $Port; };
Features { "HUB" = "TRUE"; };
"@ | Set-Content -Encoding ascii (Join-Path $WorkDir 'ircd.conf')

$p = Start-Process -FilePath $Exe -ArgumentList '-n', '-f', 'ircd.conf' -WorkingDirectory $WorkDir `
  -PassThru -WindowStyle Hidden `
  -RedirectStandardOutput (Join-Path $WorkDir 'out.txt') -RedirectStandardError (Join-Path $WorkDir 'err.txt')
Start-Sleep -Seconds 2
if ($p.HasExited) {
  Write-Host "ircd exited early with code $($p.ExitCode)"
  Get-Content (Join-Path $WorkDir 'out.txt'), (Join-Path $WorkDir 'err.txt')
  exit 1
}

function New-Client([string]$nick) {
  $c = New-Object Net.Sockets.TcpClient('127.0.0.1', $Port)
  $s = $c.GetStream(); $s.ReadTimeout = 5000
  $w = New-Object IO.StreamWriter($s); $w.NewLine = "`r`n"; $w.AutoFlush = $true
  $w.WriteLine("NICK $nick"); $w.WriteLine("USER $nick 0 * :Smoke $nick")
  [pscustomobject]@{ Client = $c; W = $w; R = (New-Object IO.StreamReader($s)) }
}

function Read-Until($cl, [string]$pattern, [int]$max = 100) {
  $lines = @()
  try {
    for ($i = 0; $i -lt $max; $i++) {
      $l = $cl.R.ReadLine(); if ($null -eq $l) { break }
      $lines += $l
      if ($l -match '^PING (.*)') { $cl.W.WriteLine("PONG $($Matches[1])") }
      if ($l -match $pattern) { return $lines }
    }
  } catch { }
  return $lines + "<<pattern '$pattern' not seen>>"
}

$failed = @()
function Check($cond, [string]$what) {
  if ($cond) { Write-Host "ok   - $what" } else { Write-Host "FAIL - $what"; $script:failed += $what }
}

try {
  $a = New-Client 'alice'
  Check ((Read-Until $a ' 376 | 422 ') -match ' 001 ') 'client registration'
  $b = New-Client 'bob'
  Check ((Read-Until $b ' 376 | 422 ') -match ' 001 ') 'second client registration'

  $a.W.WriteLine('JOIN #smoke'); $b.W.WriteLine('JOIN #smoke')
  Check ((Read-Until $b ' 366 ') -match ' 366 ') 'JOIN / NAMES'
  Start-Sleep -Milliseconds 300
  $a.W.WriteLine('PRIVMSG #smoke :hello from alice')
  Check ((Read-Until $b 'hello from alice') -match 'PRIVMSG #smoke :hello from alice') 'channel message'
  $b.W.WriteLine('PRIVMSG alice :private hi')
  Check ((Read-Until $a 'private hi') -match 'PRIVMSG alice :private hi') 'private message'

  $a.W.WriteLine('OPER oper oper')
  Check ((Read-Until $a ' 381 | 491 | 464 ') -match ' 381 ') 'OPER'

  foreach ($algorithm in @('256', '512')) {
    $hashed = New-Client "hash$algorithm"
    Check ((Read-Until $hashed ' 376 | 422 ') -match ' 001 ') "SHA-$algorithm client registration"
    $hashed.W.WriteLine("OPER oper$algorithm wrong")
    Check ((Read-Until $hashed ' 381 | 491 | 464 ') -match ' 464 ') "SHA-$algorithm rejects wrong password"
    $hashed.W.WriteLine("OPER oper$algorithm oper")
    Check ((Read-Until $hashed ' 381 | 491 | 464 ') -match ' 381 ') "SHA-$algorithm OPER"
    $hashed.Client.Close()
  }

  $b.W.WriteLine('QUIT :bye')
  Check ((Read-Until $a 'QUIT') -match 'QUIT :Quit: bye') 'QUIT is propagated'

  $many = 1..40 | ForEach-Object { New-Client "u$_" }
  $welcomed = 0
  foreach ($m in $many) { if ((Read-Until $m ' 001 | 43[0-9] ') -match ' 001 ') { $welcomed++ } }
  Check ($welcomed -eq 40) "40 parallel clients ($welcomed welcomed)"
  foreach ($m in $many) { $m.Client.Close() }

  $a.W.WriteLine('REHASH')
  Check ((Read-Until $a ' 382 ') -match ' 382 ') 'REHASH'
  $a.W.WriteLine('DIE')
  $null = $p.WaitForExit(5000)
  Check $p.HasExited 'DIE stops the server'
} catch {
  Write-Host "ERROR: $($_.Exception.Message)"
  $failed += 'unexpected error'
} finally {
  if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force }
}

if ($failed.Count -gt 0) { Write-Host "SMOKE TEST FAILED"; exit 1 }
Write-Host "SMOKE TEST PASSED"
