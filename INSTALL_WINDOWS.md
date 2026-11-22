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

With Visual Studio 2022 and OpenSSL installed via vcpkg as described below,
configure from a PowerShell prompt in the repository root:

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

## MinGW-w64

Install `mingw-w64-ucrt-x86_64-openssl` and configure from an MSYS2 UCRT64
shell (or another shell with compatible GCC, Ninja, CMake and OpenSSL):

```sh
cmake --preset mingw
cmake --build --preset mingw-release
ctest --preset mingw-release
```

The executables are placed in `build/mingw`. OpenSSL runtime DLLs must be
available when using a dynamically linked OpenSSL package.

## Options

Pass these with `-D<name>=<value>` when configuring:

| Option | Default | Meaning |
| --- | --- | --- |
| `FISH_MAX_CONNECTIONS` | `4096` | Maximum number of connections |
| `FISH_DPATH` | `.` | Directory the server changes to at startup (`-d` overrides it) |
| `FISH_CPATH` | `ircd.conf` | Default configuration file name |
| `FISH_LPATH` | `ircd.log` | Debug log file name |
| `FISH_ENABLE_TLS` | `OFF` | Enable OpenSSL TLS support |
| `FISH_ENABLE_DEBUGMODE` | `OFF` | Compile in the debugging code |
| `FISH_BUILD_TESTS` | `ON` | Build the unit and smoke tests |

### OpenSSL and TLS

With vcpkg (MSVC), set `VCPKG_ROOT` to a standalone vcpkg checkout in the
same PowerShell session used to configure. If you do not have one yet, create
and bootstrap it first:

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
commands. Configure the `msvc` preset as shown above; add
`-DFISH_ENABLE_TLS=ON` to enable TLS, or use `msvc-tls` and
`msvc-tls-release`. For Visual Studio 2019 or 2026, add the `-G` override
described above.

With MinGW, configure with `-DFISH_ENABLE_TLS=ON` to enable TLS.

## Running

Copy `doc\example.conf` to `ircd.conf`, adapt it and start the server from the
directory that contains the configuration:

```powershell
.\ircd.exe -n -f ircd.conf
```

`ircd -k` checks the configuration only. Press Ctrl+C to stop the server; the
`DIE`, `REHASH` and `RESTART` operator commands work as on Unix.

## Differences from the Unix build

* The server always stays in the foreground (there is no `fork()`); run it
  as a service wrapper or in a hidden window to detach it.
* There are no signals: `SIGHUP`-style rehash is available through `REHASH`.
  Ctrl+C and Ctrl+Break stop the server, closing the console window does too.
* The system `crypt()` is not available, so the `$CRYPT$` password mechanism is
  disabled. Use `umkpasswd -m sha256` or `umkpasswd -m sha512` for new operator
  passwords. Existing `$SMD5$` and `$PLAIN$` passwords still work.
* DNS servers are taken from the Windows network configuration instead of
  `/etc/resolv.conf`.
* `syslog` output goes to the debugger (`OutputDebugString`); use the server's
  own log files.
* S-line patterns use a built-in POSIX extended regular expression engine
  (leftmost-first matching, no back-references, bounded backtracking).
* Listening sockets use `SO_EXCLUSIVEADDRUSE`, so a second server cannot bind a
  port that is already in use.
* The `ircd/test/ircd_match_t.c` unit test needs `mmap()` and is not built.
* The IAuth program is started with `CreateProcess`; it must be a Windows
  executable that talks on stdin/stdout.
