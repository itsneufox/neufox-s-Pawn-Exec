# neufox's Pawn Exec

English | [Português (Brasil)](README.pt-BR.md)

[![open.mp](https://img.shields.io/badge/open.mp-✔-green.svg)](https://www.open.mp/)
[![SA-MP](https://img.shields.io/badge/SA--MP-✔-green.svg)](https://www.sa-mp.mp/)
[![License](https://img.shields.io/badge/License-GPL--3.0-blue.svg)](LICENSE)
[![Build](https://github.com/itsneufox/neufox-s-Pawn-Exec/actions/workflows/build.yml/badge.svg)](https://github.com/itsneufox/neufox-s-Pawn-Exec/actions/workflows/build.yml)

A small native that runs a command through the server host shell:

```pawn
#include <exec>

exec("echo hello");
```

## Features

- One native, `exec(const command[])`, that hands a command to the host shell
- The same shared library works as both a classic SA-MP plugin and an open.mp component
- The native name and return behaviour are kept compatible with the original plugin
- Linux and Windows builds, x86 and x64. No OpenSSL or other runtime dependency

## Installation

Download the archive for your platform from the [Releases](https://github.com/itsneufox/neufox-s-Pawn-Exec/releases) page, or build it yourself (see [Building](#building)).

1. Copy `exec.so` (Linux) or `exec.dll` (Windows) to the server's `components/` directory on open.mp, or `plugins/` on SA-MP
2. On SA-MP, add `exec` to the `plugins` line in `server.cfg` (`exec.so` on Linux)
3. Copy `include/exec.inc` to `pawno/include` so your scripts can compile against it

## Usage

```pawn
#include <exec>

public OnGameModeInit()
{
    exec("echo hello");
    return 1;
}
```

`exec` returns `1` once the command has been handed to the shell, and `0` if the string couldn't be read. It does not return the command's exit code or output.

The call waits for the command to finish, so a slow command will hold up the server while it runs.

`exec` intentionally passes its input to the host shell. Only call it with trusted or explicitly validated input.

## Building

Clone with submodules, then configure and build with CMake:

```sh
git clone --recurse-submodules https://github.com/itsneufox/neufox-s-Pawn-Exec.git
cd neufox-s-Pawn-Exec
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Pass `-DEXEC_VERSION=MAJOR.MINOR.PATCH` to override the default version
(`1.0.0`). Release builds use the generated version from the release workflow.

For a 32-bit Linux server, add `-DEXEC_BUILD_32BIT=ON` to the configure
command.

The plugin is written to `build/plugins/exec.so` on Linux or
`build/plugins/exec.dll` on Windows.

The `omp-sdk` and `samp-sdk` directories are Git submodules. A recursive
submodule checkout is required because the open.mp SDK has its own dependency
submodules.

### CI and releases

Pull requests and pushes to `main` or `master` build Linux and Windows x64 and
x86 artifacts. Every checkout uses recursive submodules so the SDK dependency
checkouts are available to CMake.

Releases are started manually from GitHub Actions → Release. The workflow
accepts a base version and release type (`beta`, `release-candidate`,
`stable` or `security`), then uses the repository commit count as the patch
number to create a version such as `v1.0.123`. Each archive includes the plugin
and `exec.inc`, with a SHA-256 checksum:

```text
samp-exec-plugin-{linux|windows}-{x86|x64}-{version}.{tar.gz|zip}
```

There are no `static` or `dynssl` Linux variants because this plugin does not
link to OpenSSL or another SSL runtime.

## License

This project is licensed under the GNU General Public License v3.0. See [LICENSE](LICENSE).
