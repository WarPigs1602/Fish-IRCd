# Fish-IRCd installation

Fish-IRCd is an actively developed IRC server based on Undernet's ircu2.
This guide covers building and installing it from a source checkout.

## Build requirements

You need CMake 3.21 or newer, a C compiler, GNU make, Bison, and OpenSSL
development files for operator password hashing (even if TLS is disabled).
Other TLS backends additionally require their own development files. On Debian
or Ubuntu, install the build
tools and OpenSSL development files with:

```sh
sudo apt-get update
sudo apt-get install build-essential cmake bison libssl-dev
```

## Configure and build

From the repository root, configure with your preferred TLS backend, then
compile and run the unit tests. The default installation prefix is `$HOME`:

```sh
./configure -DFISH_TLS_BACKEND=OPENSSL
make
make test
```

`FISH_TLS_BACKEND` accepts `AUTO`, `NONE`, `OPENSSL`, `GNUTLS`, or `LIBTLS`.
`AUTO` prefers OpenSSL, then GnuTLS, then libtls; if none is available, TLS is
disabled. Install the matching development package before configuring.

The wrappers require a POSIX shell and use `build/configure`. Pass
`--prefix=DIR` (or `--prefix DIR`) to configure a different installation
prefix, and pass other build options directly to `./configure`. `make check`
also runs the tests, and `make clean` cleans the build. Multi-configuration
generators use the Release configuration. CMake and the build requirements
above are still needed. Existing build caches retain their compiled-in paths;
when changing the prefix, reset `FISH_DPATH` and `FISH_SPATH` with
`-U FISH_DPATH -U FISH_SPATH` or set them explicitly, then rebuild.

## Install and configure

Install the server and its sample configuration:

```sh
make install
```

With the commands above, the server is installed as `$HOME/bin/ircd`, and the
data directory is `$HOME/lib`. The sample configuration is installed at
`$HOME/lib/example.conf`. Copy it to the default configuration filename and
edit it for your server. Do not overwrite an existing configuration you want
to keep:

```sh
cp "$HOME/lib/example.conf" "$HOME/lib/ircd.conf"
${EDITOR:-vi} "$HOME/lib/ircd.conf"
```

Generate an operator password hash and place the complete output value in the
Operator block's `password` field:

```sh
"$HOME/bin/umkpasswd" -m sha256
# Alternatively: "$HOME/bin/umkpasswd" -m sha512
```

The password is prompted interactively. Use a TLS connection for OPER because
the client sends the password to the server.

Review the configuration before exposing the server to a network. Set the
server identity, network links, operator credentials, and TLS certificate
paths as appropriate; the sample configuration is not production-ready.
Check the configuration, then start the server in the foreground:

```sh
"$HOME/bin/ircd" -k -d "$HOME/lib" -f ircd.conf
"$HOME/bin/ircd" -n -d "$HOME/lib" -f ircd.conf
```

The first command checks the configuration and exits. The second runs the
server without detaching from the terminal. Omit `-n` to let it detach.

For a system-wide installation, configure with an appropriate prefix (for
example `--prefix=/usr/local`) and install with the permissions
required for that prefix. `-DFISH_DPATH=dir` sets a different server data
directory. Set the prefix when configuring and rebuild after changing it.
Additional configuration details are in
[`doc/example.conf`](doc/example.conf) and the documentation under
[`doc/`](doc/).

Existing build caches retain their previous paths. To reset them to the
defaults, reconfigure and rebuild:

```sh
./configure -U CMAKE_INSTALL_PREFIX -U CMAKE_INSTALL_BINDIR \
  -U CMAKE_INSTALL_LIBDIR -U FISH_DPATH -U FISH_SPATH
make
```

This resets those path settings, including any custom values. Set them
explicitly instead if you need to keep custom paths.
