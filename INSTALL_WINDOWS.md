# Building Fish-IRCd on Windows

Fish-IRCd builds natively on Windows with **MSVC** (Visual Studio 2019 or newer)
or **MinGW-w64** (GCC), using CMake and a small POSIX compatibility layer in
[`windows/`](windows/).

## Requirements

* CMake 3.21 or newer (Visual Studio ships one)
* Either
  * Visual Studio with the "Desktop development with C++" workload, **or**
  * MinGW-w64 GCC with Ninja (MSYS2 `ucrt64`, WinLibs, ...) on `PATH`
* Optional: Bison (otherwise the pre-generated `windows/generated/ircd_parser.c` is used)
* OpenSSL for operator password hashing, even when TLS is disabled (see below)

## MSVC

### OpenSSL

Set `VCPKG_ROOT` to a standalone vcpkg checkout in the same PowerShell session
used to configure. If you do not have one yet, create and bootstrap it first:

```powershell
git clone https://github.com/microsoft/vcpkg.git "$env:USERPROFILE\vcpkg"
& "$env:USERPROFILE\vcpkg\bootstrap-vcpkg.bat"
```

Then set the path (adjust it if your checkout is elsewhere) and install OpenSSL:

```powershell
$env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
Test-Path "$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake"
& "$env:VCPKG_ROOT\vcpkg.exe" install openssl:x64-windows-static
```

`Test-Path` must return `True`. If `VCPKG_ROOT` is unset, CMake reports a
missing `/scripts/buildsystems/vcpkg.cmake`. Visual Studio's bundled vcpkg may
not support classic `vcpkg install`; use a standalone checkout for these
commands.

### Configure, build, and test

With Visual Studio 2022 and OpenSSL installed via vcpkg, configure from a
PowerShell prompt in the repository root:

```powershell
cmake --preset msvc "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static
cmake --build --preset msvc-release
ctest --preset msvc-release
```

The preset selects the Visual Studio 2022 generator, even if `CMAKE_GENERATOR`
is set to Ninja. For Visual Studio 2019 or 2026, select the installed version
explicitly when configuring, for example:

```powershell
cmake --preset msvc -G "Visual Studio 16 2019" "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static
# Or use -G "Visual Studio 18 2026"
```

Use the same `-G` override with `msvc-tls` if needed. If a previous
configuration selected a different generator, remove its CMake cache before
configuring again:

```powershell
Remove-Item -LiteralPath .\build\msvc\CMakeCache.txt
cmake --preset msvc "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static
```

For `msvc-tls`, remove `build\msvc-tls\CMakeCache.txt` instead. Removing the
cache resets previously configured options.

The executables (`ircd.exe`, `umkpasswd.exe`, `convert-conf.exe`) are placed in
`build\msvc\Release`. They are statically linked against the C runtime.
To enable TLS, add `-DFISH_ENABLE_TLS=ON` when configuring, or use the
`msvc-tls` and `msvc-tls-release` presets. For Visual Studio 2019 or 2026,
add the `-G` override described above.

### Install

Install the Release build:

```powershell
cmake --install build\msvc --config Release
```

By default, programs are installed in `$env:USERPROFILE\bin` and the sample
configuration in `$env:USERPROFILE\lib`. Set `CMAKE_INSTALL_PREFIX` when
configuring to choose another installation root, and rebuild after changing
it. `cmake --install --prefix` alone does not update the compiled-in data path.
Existing build caches retain their previous paths. To reset those settings,
including custom values, reconfigure and rebuild:

```powershell
cmake --preset msvc -U CMAKE_INSTALL_PREFIX -U CMAKE_INSTALL_BINDIR -U CMAKE_INSTALL_LIBDIR -U FISH_DPATH
cmake --build --preset msvc-release
```

## MinGW-w64

### Configure, build, and test

Install `mingw-w64-ucrt-x86_64-openssl` and configure from an MSYS2 UCRT64
shell (or another shell with POSIX `sh`, GNU make, GCC, Ninja, CMake and
OpenSSL):

```sh
./configure -G Ninja
make
make test
```

The executables are placed in `build/configure`. OpenSSL runtime DLLs must be
available when using a dynamically linked OpenSSL package. `make check` also
runs the tests, and `make clean` cleans the build. To enable TLS, configure
with `./configure -G Ninja -DFISH_ENABLE_TLS=ON`.

### Install

From the same shell, install the build:

```sh
make install
```

By default, programs are installed in `%USERPROFILE%\bin` and the sample
configuration in `%USERPROFILE%\lib`. Pass `--prefix=DIR` or `--prefix DIR`
to `./configure` to choose another installation root. If changing the prefix
in an existing build, reset `FISH_DPATH` with `-U FISH_DPATH` or set it
explicitly, then rebuild. See [`INSTALL.md`](INSTALL.md) for wrapper options.

## Options

Pass these with `-D<name>=<value>` when configuring:

| Option | Default | Meaning |
| --- | --- | --- |
| `FISH_MAX_CONNECTIONS` | `4096` | Maximum number of connections |
| `FISH_DPATH` | `<install prefix>\lib` | Directory the server changes to at startup (`-d` overrides it) |
| `FISH_CPATH` | `ircd.conf` | Default configuration file name |
| `FISH_LPATH` | `ircd.log` | Debug log file name |
| `FISH_ENABLE_TLS` | `OFF` | Enable OpenSSL TLS support |
| `FISH_ENABLE_DEBUGMODE` | `OFF` | Compile in the debugging code |
| `FISH_BUILD_TESTS` | `ON` | Build the unit and smoke tests |

To enable debug logging, configure with `-DFISH_ENABLE_DEBUGMODE=ON`, rebuild,
and start the server with `-x 3`. With `-n`, debug output goes to the terminal;
in background mode it goes to `ircd.log` in the data directory by default.

## Running

Copy the installed sample configuration to `ircd.conf` and adapt it. Do not
overwrite an existing configuration you want to keep:

```powershell
Copy-Item "$env:USERPROFILE\lib\example.conf" "$env:USERPROFILE\lib\ircd.conf"
```

Check the configuration, then start the server in the background:

```powershell
& "$env:USERPROFILE\bin\ircd.exe" -k
& "$env:USERPROFILE\bin\ircd.exe"
```

The launcher exits after creating the detached process; this does not
guarantee that server initialization succeeded. Check the configured server log
and PID file (`ircd.pid` in the data directory by default); a PID file can
remain after the server exits. Stop a running server with the IRC operator
command `DIE`.

To keep the server in the foreground instead, use:

```powershell
& "$env:USERPROFILE\bin\ircd.exe" -n
```

Press Ctrl+C to stop a foreground server; the `DIE`, `REHASH` and `RESTART`
operator commands work in either mode.
Use `-d` to run with a different data directory, including when running an
executable directly from the build directory.

### Signals

Windows has no `kill`. Send the equivalent of `SIGHUP` (reload the
configuration) or `SIGTERM`/`SIGINT` (stop the server) with:

```powershell
& "$env:USERPROFILE\bin\ircd.exe" --signal hup
& "$env:USERPROFILE\bin\ircd.exe" --signal term "C:\path\to\ircd.pid"
```

The optional argument is a process ID or a PID file; without it `ircd.pid` in
the default data directory is used. Only the user who started the server, an
administrator or SYSTEM may signal it.

### Windows service

From an elevated prompt, install the server as an automatically started
service (delayed start, restarted after crashes). Paths must be absolute and
options after the name are passed to the server:

```powershell
& "$env:USERPROFILE\bin\ircd.exe" --install-service FishIRCd -d "$env:USERPROFILE\lib"
net start FishIRCd
```

The name is optional and defaults to `FishIRCd`. Messages that Unix servers
send to `syslog` are written to the Windows Event Log (Application log, source
`FishIRCd`). `net stop FishIRCd` stops the server, `sc control FishIRCd
paramchange` reloads the configuration, and the `RESTART` operator command
restarts the service. Remove it with:

```powershell
& "$env:USERPROFILE\bin\ircd.exe" --uninstall-service FishIRCd
```

## Differences from the Unix build

* Background mode starts a detached process rather than using `fork()`.
* There are no POSIX signals: use `ircd.exe --signal`, the `REHASH`, `DIE`
  and `RESTART` operator commands or, for a service, `sc control`.
  Ctrl+C, Ctrl+Break and closing the console window stop a foreground server.
* DNS servers are taken from the Windows network configuration instead of
  `/etc/resolv.conf`.
* For console runs, `syslog` output goes to the debugger (`OutputDebugString`);
  use the server's own log files. A service logs to the Event Log.
* Files are always opened in binary mode, so logs and the PID file use `\n`
  line endings as on Unix.
* S-line patterns use a built-in POSIX extended regular expression engine
  (leftmost-first matching, no back-references, bounded backtracking).
* Listening sockets use `SO_EXCLUSIVEADDRUSE`, so a second server cannot bind a
  port that is already in use.
