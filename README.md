# SA-MP Exec Plugin

A small native that runs a command through the server host shell:

```pawn
#include <exec>

exec("echo hello");
```

The same shared library works as both a classic SA-MP plugin and an open.mp
component. The native name and return behaviour are kept compatible with the
original plugin.

## Build

Clone with submodules, then configure and build with CMake:

```sh
git clone --recurse-submodules https://github.com/itsneufox/SA-MP-Exec-Plugin.git
cd SA-MP-Exec-Plugin
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Pass `-DEXEC_VERSION=MAJOR.MINOR.PATCH` to override the default version
(`1.0.0`). Release builds use the generated version from the release workflow.

For a 32-bit Linux server, add `-DEXEC_BUILD_32BIT=ON` to the configure
command.

The plugin is written to `build/plugins/exec.so` on Linux or
`build/plugins/exec.dll` on Windows. Copy it to the server's plugin/component
directory and copy `include/exec.inc` to `pawno/include` when compiling a
Pawn script.

The `omp-sdk` and `samp-sdk` directories are Git submodules. A recursive
submodule checkout is required because the open.mp SDK has its own dependency
submodules.

`exec` intentionally passes its input to the host shell. Only call it with
trusted or explicitly validated input.

## CI and releases

Pull requests and pushes to `main` or `master` build Linux and Windows x64 and
x86 artifacts. Every checkout uses recursive submodules so the SDK dependency
checkouts are available to CMake.

Releases are started manually from GitHub Actions → Release. The workflow
accepts a base version and release type, then appends the repository commit
count to create a version such as `v1.0.123`. Each archive includes the plugin
and `exec.inc`, with a SHA-256 checksum:

```text
samp-exec-plugin-{linux|windows}-{x86|x64}-{version}.{tar.gz|zip}
```

There are no `static` or `dynssl` Linux variants because this plugin does not
link to OpenSSL or another SSL runtime.
