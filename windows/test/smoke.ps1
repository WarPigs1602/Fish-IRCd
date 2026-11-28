# Smoke test for the Windows build: starts ircd.exe with a minimal
# configuration and exercises registration, channels, OPER, QUIT and many
# parallel connections over the loopback interface.
param(
  [Parameter(Mandatory = $true)][string]$Exe,
  [Parameter(Mandatory = $true)][string]$Generator,
  [Parameter(Mandatory = $true)][string]$IAuthHelper,
  [string]$WorkDir = (Join-Path $env:TEMP 'fish-ircd-smoke'),
  [int]$Port = 17601,
  [switch]$DebugLogging,
  [string]$DebugLogPath
)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force $WorkDir | Out-Null
$debugArgs = @()
if ($DebugLogging) { $debugArgs = @('-x', '3') }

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

$p = Start-Process -FilePath $Exe -ArgumentList (@('-n', '-d', "`"$WorkDir`"", '-f', 'ircd.conf') + $debugArgs) -WorkingDirectory $WorkDir `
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
  $a.W.WriteLine('LIST #smoke*,#smoke')
  Check ((Read-Until $a ' 323 ') -match ' 322 .* #smoke ') 'LIST wildcard followed by channel'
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
  if ($DebugLogging) {
    Check ((Get-Content -Raw (Join-Path $WorkDir 'out.txt')) -match 'isatty = [01]') 'debug logging initializes'
  }
} catch {
  Write-Host "ERROR: $($_.Exception.Message)"
  $failed += 'unexpected error'
} finally {
  if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force }
}

$relativeDir = "background $([guid]::NewGuid().ToString('N'))"
$backgroundDir = Join-Path $WorkDir $relativeDir
$pidFile = Join-Path $backgroundDir 'ircd.pid'
$background = $null
$launcher = $null
$configCheck = $null
$foregroundPort = $Port
$listener = New-Object Net.Sockets.TcpListener([Net.IPAddress]::Loopback, 0)
$listener.Start()
$Port = $listener.LocalEndpoint.Port
$listener.Stop()
New-Item -ItemType Directory -Path $backgroundDir | Out-Null
(Get-Content -Raw (Join-Path $WorkDir 'ircd.conf')).Replace("port = $foregroundPort;", "port = $Port;") |
  Set-Content -Encoding ascii (Join-Path $backgroundDir 'ircd.conf')
Set-Content -Encoding ascii $pidFile '999999999999999999'

function Wait-BackgroundProcess([int]$previousPid) {
  for ($i = 0; $i -lt 100; $i++) {
    $text = [string](Get-Content -Raw $pidFile)
    $serverPid = 0
    if ([int]::TryParse($text.Trim(), [ref]$serverPid) -and $serverPid -gt 0 -and $serverPid -ne $previousPid) {
      $candidate = Get-Process -Id $serverPid -ErrorAction SilentlyContinue
      if ($candidate -and $candidate.Path -eq [IO.Path]::GetFullPath($Exe)) { return $candidate }
    }
    Start-Sleep -Milliseconds 100
  }
  throw 'Detached server did not write a valid PID'
}

function Wait-BackgroundClient([string]$nick) {
  for ($i = 0; $i -lt 100; $i++) {
    try { return New-Client $nick } catch { Start-Sleep -Milliseconds 100 }
  }
  throw 'Detached server did not accept connections'
}

try {
  $configCheck = Start-Process -FilePath $Exe -ArgumentList '-k', '-d', "`"$relativeDir`"", '-f', 'ircd.conf' `
    -WorkingDirectory $WorkDir -PassThru -WindowStyle Hidden
  if (-not $configCheck.WaitForExit(10000) -or $configCheck.ExitCode -ne 0) {
    throw 'Configuration check did not exit successfully'
  }
  Check $true 'configuration check remains in foreground'
  $invalidInfo = New-Object Diagnostics.ProcessStartInfo
  $invalidInfo.FileName = $Exe
  $invalidInfo.Arguments = "-d `"$relativeDir-missing`""
  $invalidInfo.WorkingDirectory = $WorkDir
  $invalidInfo.UseShellExecute = $false
  $invalidInfo.CreateNoWindow = $true
  $invalidInfo.RedirectStandardError = $true
  $invalid = [Diagnostics.Process]::Start($invalidInfo)
  try {
    if (-not $invalid.WaitForExit(10000)) { throw 'Invalid startup did not exit' }
    Check ($invalid.ExitCode -eq 2 -and $invalid.StandardError.ReadToEnd() -match 'Cannot chdir') `
      'background launcher reports invalid data directory'
  } finally {
    if (-not $invalid.HasExited) { Stop-Process -Id $invalid.Id -Force }
    $invalid.Dispose()
  }
  $serviceInfo = New-Object Diagnostics.ProcessStartInfo
  $serviceInfo.FileName = $Exe
  $serviceInfo.Arguments = "-S FishIRCdSmoke -d `"$relativeDir`" -f ircd.conf"
  $serviceInfo.WorkingDirectory = $WorkDir
  $serviceInfo.UseShellExecute = $false
  $serviceInfo.CreateNoWindow = $true
  $serviceInfo.RedirectStandardError = $true
  $serviceProbe = [Diagnostics.Process]::Start($serviceInfo)
  try {
    if (-not $serviceProbe.WaitForExit(40000)) { throw 'Service mode outside the SCM did not exit' }
    Check ($serviceProbe.ExitCode -eq 2 -and $serviceProbe.StandardError.ReadToEnd() -match 'service control manager') `
      'service mode requires the service control manager'
  } finally {
    if (-not $serviceProbe.HasExited) { Stop-Process -Id $serviceProbe.Id -Force }
    $serviceProbe.Dispose()
  }
  $background = Start-Process -FilePath $Exe -ArgumentList (@('-n', '-d', "`"$relativeDir`"", '-f', 'ircd.conf') + $debugArgs) `
    -WorkingDirectory $WorkDir -PassThru -WindowStyle Hidden
  $client = Wait-BackgroundClient 'fgrestart'
  Check ((Read-Until $client ' 376 | 422 ') -match ' 001 ') 'foreground server accepts clients'
  $client.W.WriteLine('OPER oper oper')
  Check ((Read-Until $client ' 381 | 491 | 464 ') -match ' 381 ') 'foreground server OPER'
  $oldPid = $background.Id
  $client.W.WriteLine('RESTART')
  if (-not $background.WaitForExit(10000)) { throw 'Foreground server did not exit for restart' }
  $client.Client.Close()
  $background = Wait-BackgroundProcess $oldPid
  $client = Wait-BackgroundClient 'fgrestart2'
  Check ((Read-Until $client ' 376 | 422 ') -match ' 001 ') 'restarted foreground server accepts clients'
  $client.W.WriteLine('OPER oper oper')
  Check ((Read-Until $client ' 381 | 491 | 464 ') -match ' 381 ') 'restarted foreground server OPER'
  $client.W.WriteLine('DIE')
  if (-not $background.WaitForExit(10000)) { throw 'DIE did not stop restarted foreground server' }
  $client.Client.Close()
  $launcher = Start-Process -FilePath $Exe -ArgumentList (@('-d', "`"$relativeDir`"", '-f', 'ircd.conf') + $debugArgs) `
    -WorkingDirectory $WorkDir -PassThru -WindowStyle Hidden
  if (-not $launcher.WaitForExit(10000) -or $launcher.ExitCode -ne 0) {
    throw 'Background launcher did not exit successfully'
  }
  Check $true 'background launcher exits successfully'
  $background = Wait-BackgroundProcess 0
  Check ($background.Id -ne $launcher.Id -and -not $background.HasExited) 'detached server remains running'
  $client = Wait-BackgroundClient 'bgoper'
  Check ((Read-Until $client ' 376 | 422 ') -match ' 001 ') 'detached server accepts clients'
  if ($DebugLogging) {
    $logPath = $DebugLogPath
    if (-not [IO.Path]::IsPathRooted($logPath)) { $logPath = Join-Path $backgroundDir $logPath }
    Check ((Test-Path -LiteralPath $logPath) -and
      ((Get-Content -Raw -LiteralPath $logPath) -match 'Server ready')) 'detached debug log contains startup message'
  }
  $startInfo = New-Object Diagnostics.ProcessStartInfo
  $startInfo.FileName = $Exe
  $startInfo.Arguments = "-n -d `"$relativeDir`" -f ircd.conf"
  $startInfo.WorkingDirectory = $WorkDir
  $startInfo.UseShellExecute = $false
  $startInfo.CreateNoWindow = $true
  $startInfo.RedirectStandardError = $true
  $duplicate = [Diagnostics.Process]::Start($startInfo)
  try {
    if (-not $duplicate.WaitForExit(10000)) { throw 'Duplicate server did not exit' }
    Check ($duplicate.ExitCode -eq 2 -and
      $duplicate.StandardError.ReadToEnd() -match 'Failed to lock PID file') `
      'duplicate server reports PID lock failure'
  } finally {
    if (-not $duplicate.HasExited) { Stop-Process -Id $duplicate.Id -Force }
    $duplicate.Dispose()
  }
  $client.W.WriteLine('OPER oper oper')
  Check ((Read-Until $client ' 381 | 491 | 464 ') -match ' 381 ') 'detached server OPER'
  $oldPid = $background.Id
  $client.W.WriteLine('RESTART')
  Check ($background.WaitForExit(10000)) 'detached server exits for restart'
  $client.Client.Close()
  $background = Wait-BackgroundProcess $oldPid
  $client = Wait-BackgroundClient 'bgoper2'
  Check ((Read-Until $client ' 376 | 422 ') -match ' 001 ') 'restarted detached server accepts clients'
  $client.W.WriteLine('OPER oper oper')
  Check ((Read-Until $client ' 381 | 491 | 464 ') -match ' 381 ') 'restarted server OPER'
  & $Exe --signal hup $pidFile
  Check ($LASTEXITCODE -eq 0) '--signal hup reaches the detached server'
  $client.W.WriteLine('PING :after-hup')
  Check ((Read-Until $client 'after-hup') -match 'PONG') 'server keeps running after --signal hup'
  & $Exe --signal term $pidFile
  Check ($LASTEXITCODE -eq 0) '--signal term reaches the detached server'
  Check ($background.WaitForExit(10000)) '--signal term stops detached server'
  $previousPreference = $ErrorActionPreference
  $ErrorActionPreference = 'Continue'
  $null = & $Exe --signal term $pidFile 2>&1
  $staleExit = $LASTEXITCODE
  $ErrorActionPreference = $previousPreference
  Check ($staleExit -ne 0) '--signal fails for a stopped server'
  $client.Client.Close()
} catch {
  Write-Host "ERROR: $($_.Exception.Message)"
  $failed += 'background test error'
} finally {
  if ($background -and -not $background.HasExited) { Stop-Process -Id $background.Id -Force }
  if ($launcher -and -not $launcher.HasExited) { Stop-Process -Id $launcher.Id -Force }
  if ($configCheck -and -not $configCheck.HasExited) { Stop-Process -Id $configCheck.Id -Force }
  Remove-Item -LiteralPath $backgroundDir -Recurse -Force
}

$iauthDir = Join-Path $WorkDir "iauth $([guid]::NewGuid().ToString('N'))"
$marker = Join-Path $iauthDir 'iauth.txt'
$listener = New-Object Net.Sockets.TcpListener([Net.IPAddress]::Loopback, 0)
$listener.Start()
$Port = $listener.LocalEndpoint.Port
$listener.Stop()
New-Item -ItemType Directory -Path $iauthDir | Out-Null
$iauthExe = [IO.Path]::GetFullPath($IAuthHelper).Replace('\', '/')
$iauthMarker = $marker.Replace('\', '/')
$config = (Get-Content -Raw (Join-Path $WorkDir 'ircd.conf')).Replace("port = $foregroundPort;", "port = $Port;")
@"
$config
IAuth { program = "$iauthExe" "--iauth-stub" "$iauthMarker"; };
"@ | Set-Content -Encoding ascii (Join-Path $iauthDir 'ircd.conf')
$iauthServer = $null
$client = $null
$iauthDebugArgs = @()
if ($DebugLogging) { $iauthDebugArgs = @('-x', '9') }
try {
  $iauthServer = Start-Process -FilePath $Exe -ArgumentList (@('-n', '-d', "`"$iauthDir`"", '-f', 'ircd.conf') + $iauthDebugArgs) `
    -WorkingDirectory $iauthDir -PassThru -WindowStyle Hidden `
    -RedirectStandardOutput (Join-Path $iauthDir 'out.txt') -RedirectStandardError (Join-Path $iauthDir 'err.txt')
  for ($i = 0; $i -lt 100; $i++) {
    if ($iauthServer.HasExited) { throw 'IAuth test server exited' }
    if ((Test-Path -LiteralPath $marker) -and ((Get-Content -Raw -LiteralPath $marker) -match 'ready')) { break }
    Start-Sleep -Milliseconds 100
  }
  if ($i -eq 100) { throw 'IAuth helper did not receive server initialization' }
  $client = Wait-BackgroundClient 'iauthcheck'
  Check ((Read-Until $client ' 376 | 422 ') -match ' 001 ') 'IAuth-approved client registration'
  Check ((Get-Content -Raw -LiteralPath $marker) -match 'client') 'IAuth helper received client query'
  $client.W.WriteLine('OPER oper oper')
  Check ((Read-Until $client ' 381 | 491 | 464 ') -match ' 381 ') 'IAuth test OPER'
  $client.W.WriteLine('DIE')
  Check ($iauthServer.WaitForExit(10000)) 'DIE stops IAuth test server'
} catch {
  Write-Host "ERROR: $($_.Exception.Message)"
  if ($iauthServer) { Get-Content (Join-Path $iauthDir 'out.txt'), (Join-Path $iauthDir 'err.txt') -ErrorAction Continue }
  $failed += 'IAuth test error'
} finally {
  if ($client) { $client.Client.Close() }
  if ($iauthServer -and -not $iauthServer.HasExited) { Stop-Process -Id $iauthServer.Id -Force }
  for ($i = 0; $i -lt 50; $i++) {
    try { Remove-Item -LiteralPath $iauthDir -Recurse -Force; break } catch { Start-Sleep -Milliseconds 100 }
  }
  if (Test-Path -LiteralPath $iauthDir) { $failed += 'IAuth test cleanup' }
}

if ($failed.Count -gt 0) { Write-Host "SMOKE TEST FAILED"; exit 1 }
Write-Host "SMOKE TEST PASSED"
