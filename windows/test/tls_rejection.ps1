param(
  [Parameter(Mandatory = $true)][string]$Exe,
  [Parameter(Mandatory = $true)][string]$CertDir,
  [Parameter(Mandatory = $true)][string]$WorkDir
)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force $WorkDir | Out-Null
Copy-Item (Join-Path $CertDir 'hub.pem') (Join-Path $WorkDir 'hub.pem')
Copy-Item (Join-Path $CertDir 'hub.key') (Join-Path $WorkDir 'hub.key')
Copy-Item (Join-Path $CertDir 'ca.pem') (Join-Path $WorkDir 'ca.pem')

function Get-FreePort {
  $listener = [Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback, 0)
  $listener.Start()
  $port = $listener.LocalEndpoint.Port
  $listener.Stop()
  return $port
}

$plainPort = Get-FreePort
do { $tlsPort = Get-FreePort } while ($tlsPort -eq $plainPort)
do { $maskedPort = Get-FreePort } while ($maskedPort -eq $plainPort -or $maskedPort -eq $tlsPort)
do { $maskedTlsPort = Get-FreePort } while ($maskedTlsPort -eq $plainPort -or $maskedTlsPort -eq $tlsPort -or $maskedTlsPort -eq $maskedPort)
do { $verifiedPort = Get-FreePort } while ($verifiedPort -eq $plainPort -or $verifiedPort -eq $tlsPort -or $verifiedPort -eq $maskedPort -or $verifiedPort -eq $maskedTlsPort)

@"
General { name = "irc.example.net"; vhost = "127.0.0.1"; description = "TLS rejection test"; numeric = 1; tls certfile = "hub.pem"; tls keyfile = "hub.key"; };
Admin { Location = "Test"; Location = "Test"; Contact = "root@localhost"; };
Class { name = "Local"; pingfreq = 90 seconds; sendq = 160000; maxlinks = 100; };
Client { ip = "127.*"; class = "Local"; };
Port { port = $plainPort; };
Port { port = $tlsPort; tls = yes; };
Port { port = $maskedPort; mask = "192.168.*"; };
Port { port = $maskedTlsPort; mask = "192.168.*"; tls = yes; };
Port { port = $verifiedPort; tls = yes; tls cacertfile = "ca.pem"; tls verifypeer = yes; };
Features { "IPCHECK_CLONE_LIMIT" = "2"; "IPCHECK_CLONE_PERIOD" = "3"; "IPCHECK_CLONE_DELAY" = "0"; };
"@ | Set-Content -Encoding ascii (Join-Path $WorkDir 'ircd.conf')

$server = Start-Process -FilePath $Exe -ArgumentList '-n', '-d', "`"$WorkDir`"", '-f', 'ircd.conf' `
  -WorkingDirectory $WorkDir -PassThru -WindowStyle Hidden `
  -RedirectStandardOutput (Join-Path $WorkDir 'out.txt') -RedirectStandardError (Join-Path $WorkDir 'err.txt')
try {
  Start-Sleep -Seconds 2
  if ($server.HasExited) { throw "ircd exited: $(Get-Content -Raw (Join-Path $WorkDir 'err.txt'))" }

  function Read-Initial([int]$port) {
    $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $port)
    try {
      $stream = $client.GetStream()
      $stream.ReadTimeout = 1500
      $bytes = New-Object byte[] 512
      try {
        $count = $stream.Read($bytes, 0, $bytes.Length)
        return [Text.Encoding]::ASCII.GetString($bytes, 0, $count)
      } catch [IO.IOException] {
        if ($_.Exception.InnerException -is [Net.Sockets.SocketException] -and
            $_.Exception.InnerException.SocketErrorCode -eq [Net.Sockets.SocketError]::TimedOut) {
          return $null
        }
        throw
      }
    } finally { $client.Close() }
  }

  $masked = Read-Initial $maskedPort
  if ($masked -notmatch 'ERROR :Use another port') { throw "Plain mask rejection missing: $masked" }
  $maskedTls = Read-Initial $maskedTlsPort
  if ($null -eq $maskedTls -or $maskedTls -ne '') { throw "TLS mask rejection sent plaintext or did not close: $maskedTls" }

  $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $tlsPort)
  $stream = $null
  try {
    $stream = [Net.Security.SslStream]::new($client.GetStream(), $false, { $true })
    $stream.AuthenticateAsClient('tls-hub.test.net')
  } finally { if ($stream) { $stream.Dispose() }; $client.Close() }

  $rejected = $false
  for ($i = 0; $i -lt 5; $i++) {
    $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $tlsPort)
    $stream = $null
    try {
      $stream = [Net.Security.SslStream]::new($client.GetStream(), $false, { $true })
      $stream.ReadTimeout = 5000
      $stream.AuthenticateAsClient('tls-hub.test.net')
      $registration = [Text.Encoding]::ASCII.GetBytes("NICK throttle-test`r`nUSER test 0 * :Test`r`n")
      $stream.Write($registration, 0, $registration.Length)
      $reader = [IO.StreamReader]::new($stream)
      $response = $reader.ReadLine()
      if ($response -match '^ERROR :Your host is trying to \(re\)connect too fast -- throttled$') {
        $rejected = $true
        break
      }
      if ($response -notmatch '^NOTICE AUTH ') { throw "Unexpected TLS response: $response" }
    } finally { if ($stream) { $stream.Dispose() }; $client.Close() }
  }
  if (-not $rejected) { throw 'TLS throttle did not send an encrypted rejection' }
  $plain = Read-Initial $plainPort
  if ($plain -notmatch 'ERROR :Your host is trying to \(re\)connect too fast -- throttled') {
    throw "Plain throttle rejection missing: $plain"
  }

  $stalled = @()
  try {
    for ($i = 0; $i -lt 16; $i++) {
      $stalled += [Net.Sockets.TcpClient]::new('127.0.0.1', $tlsPort)
    }
    Start-Sleep -Milliseconds 500
    $overflow = Read-Initial $tlsPort
    if ($null -eq $overflow -or $overflow -ne '') {
      throw "TLS rejection limit did not close the excess connection: $overflow"
    }
    $stream = $stalled[0].GetStream()
    $stream.ReadTimeout = 8000
    $bytes = New-Object byte[] 1
    if ($stream.Read($bytes, 0, 1) -ne 0) { throw 'Stalled TLS handshake received plaintext' }
  } finally {
    foreach ($connection in $stalled) { $connection.Close() }
  }

  $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $tlsPort)
  try {
    $stream = [Net.Security.SslStream]::new($client.GetStream(), $false, { $true })
    $stream.AuthenticateAsClient('tls-hub.test.net')
  } finally { $client.Close() }

  $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $verifiedPort)
  $stream = $null
  $received = 0
  try {
    $stream = [Net.Security.SslStream]::new($client.GetStream(), $false, { $true })
    $stream.ReadTimeout = 5000
    try {
      $stream.AuthenticateAsClient('tls-hub.test.net')
      $bytes = New-Object byte[] 512
      $received = $stream.Read($bytes, 0, $bytes.Length)
    } catch [System.Management.Automation.MethodInvocationException] {
      $cause = $_.Exception.InnerException
      if ($cause -isnot [Security.Authentication.AuthenticationException] -and
          $cause -isnot [IO.IOException]) { throw }
      if ($cause.InnerException -is [Net.Sockets.SocketException] -and
          $cause.InnerException.SocketErrorCode -eq [Net.Sockets.SocketError]::TimedOut) { throw }
    }
    if ($received -ne 0) { throw 'TLS session without a client certificate reached the verified listener' }
  } finally { if ($stream) { $stream.Dispose() }; $client.Close() }

  $rejected = $false
  for ($i = 0; $i -lt 5; $i++) {
    $client = [Net.Sockets.TcpClient]::new('127.0.0.1', $tlsPort)
    $stream = $null
    try {
      $stream = [Net.Security.SslStream]::new($client.GetStream(), $false, { $true })
      $stream.ReadTimeout = 8000
      $stream.AuthenticateAsClient('tls-hub.test.net')
      $reader = [IO.StreamReader]::new($stream)
      $response = $reader.ReadLine()
      if ($response -match '^ERROR :Your host is trying to \(re\)connect too fast -- throttled$') {
        $rejected = $true
        if ($null -ne $reader.ReadLine()) { throw 'Unexpected data after TLS throttle rejection' }
        break
      }
      if ($response -notmatch '^NOTICE AUTH ') { throw "Unexpected TLS response: $response" }
    } finally { if ($stream) { $stream.Dispose() }; $client.Close() }
  }
  if (-not $rejected) { throw 'TLS throttle did not reject the idle client' }
} finally {
  if (-not $server.HasExited) { Stop-Process -Id $server.Id -Force }
}
