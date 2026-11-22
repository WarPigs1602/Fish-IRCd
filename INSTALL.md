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

From the repository root, configure the POSIX build with your preferred
installation prefix and TLS backend, then compile and run the unit tests:

```sh
cmake --preset posix -DCMAKE_INSTALL_PREFIX="$HOME" -DFISH_TLS_BACKEND=OPENSSL
cmake --build --preset posix-release --parallel
ctest --preset posix-release
```

`FISH_TLS_BACKEND` accepts `AUTO`, `NONE`, `OPENSSL`, `GNUTLS`, or `LIBTLS`.
`AUTO` prefers OpenSSL, then GnuTLS, then libtls; if none is available, TLS is
disabled. Install the matching development package before configuring. Other
build options can be inspected with `cmake -LAH -N build/posix`.

## Install and configure

Install the server and its sample configuration:

```sh
cmake --install build/posix
```

With the commands above, the server is installed as `$HOME/bin/ircd`, and the
data directory is `$HOME/lib`. The sample configuration is installed at
`$HOME/lib/example.conf`. Copy it to the default configuration filename and
edit it for your server:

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
example `-DCMAKE_INSTALL_PREFIX=/usr/local`) and install with the permissions
required for that prefix. `-DFISH_DPATH=dir` sets a different server data
directory. Additional configuration details are in
[`doc/example.conf`](doc/example.conf) and the documentation under
[`doc/`](doc/).
