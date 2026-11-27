# Building Fish-IRCd on macOS

This guide covers a native POSIX build on macOS using the Xcode Command Line
Tools and Homebrew.

## Install prerequisites

Install the Xcode Command Line Tools if they are not already available:

```sh
xcode-select --install
```

Then install CMake, Bison, and OpenSSL with [Homebrew](https://brew.sh/):

```sh
brew install cmake bison openssl@3
```

## Configure, build, and test

Run the following commands from the repository root. Homebrew may install
Bison and OpenSSL outside the standard search paths, so the commands pass
their locations explicitly. The default install prefix is `$HOME`:

```sh
export PATH="$(brew --prefix bison)/bin:$PATH"
./configure \
  -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)" \
  -DFISH_TLS_BACKEND=OPENSSL
make
make test
```

The wrappers require a POSIX shell and GNU make and use `build/configure`. Pass
`--prefix=DIR` or `--prefix DIR` to select another install prefix and pass
other build options directly to `./configure`. `make check` also runs the
tests, and `make clean` cleans the build. CMake and the prerequisites above
are still required. If the prefix changes in an existing cache, reset
`FISH_DPATH` and `FISH_SPATH` with `-U FISH_DPATH -U FISH_SPATH` or set them
explicitly, then rebuild.

## Install

Install the server and sample configuration under `$HOME`:

```sh
make install
```

The server is installed at `$HOME/bin/ircd`, and the sample configuration at
`$HOME/lib/example.conf`. See the [installation guide](INSTALL.md) for
instructions on editing the configuration and starting the server.

Existing build caches retain their previous paths. To reset them to the
defaults, reconfigure and rebuild:

```sh
./configure -U CMAKE_INSTALL_PREFIX -U CMAKE_INSTALL_BINDIR \
  -U CMAKE_INSTALL_LIBDIR -U FISH_DPATH -U FISH_SPATH \
  -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)" -DFISH_TLS_BACKEND=OPENSSL
make
make install
```

This resets those path settings, including custom values. Configure a
different prefix explicitly if needed.
