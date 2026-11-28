# About

Xyty is a compatibility layer for running Xbox Series X|S executables natively on Windows. 

Xyty continues the AnyBox compatibility layer under a new name; see [CHANGELOG.md](CHANGELOG.md) for the release history.

## Status

Xbox shader pipeline integration is in development. Even the test app does not render a frame yet. It currently reaches graphics initialization and compute pipeline creation.
Work on full shader support now.

Seven system libraries have been created, plus the console file translation library `xytyfile.dll`. Implementations exist for 37 exported functions; three exports remain stubs. Some implemented functions still have unsupported modes. Launch has been tested with the test app's executable.

Unimplemented functions throw a C++ exception. Cross-library stack unwinding and destructor execution are verified by tests. The test app reaches an unimplemented function and terminates with an unhandled MSVC-compatible C++ exception; its call stack is visible in the debugger. Destructor execution during unwinding through the test app's code has not been verified.

## Console paths

Xbox Series X|S executables address their package through console drive letters; the package root lives at `G:\`. Host Windows has no such drive, so the first package access of an unmodified executable - `GetFileAttributesW` on a `G:\<file>` path - fails and the executable stops at its own breakpoint. A library named like an API set (`api-ms-win-core-file-l1-1-0.dll`) cannot intercept those imports because Windows resolves API set names against the host, and `subst` is only a per-session drive mapping that can collide with real drives.

Xyty solves this in the relinker: `xyty_relink` rewrites import and delay-import descriptor names starting with `api-ms-win-core-file` to `xytyfile.dll` (use `--no-file-redirects` to disable). `xytyfile.dll` translates console paths to host paths and delegates to the real Windows file functions, exactly as AnyPS5 does for its file APIs. Address and lookup tables are left untouched, so every bound import keeps its slot.

The default mapping is `G:` to the package root - the directory of the main executable:

| Setting | Effect |
| --- | --- |
| `XYTY_PACKAGE_ROOT` | Overrides the host directory that `G:` maps to. |
| `XYTY_DRIVE_<A..Z>` | Maps another console drive (or replaces `G:`), for example `XYTY_DRIVE_D=E:\scratch`. |

`GetLogicalDrives` and `GetLogicalDriveStrings` report the console drive view rather than the host drive layout, so executables that enumerate volumes see their console namespace. Functions missing from the `xytyfile.dll` surface fail at load time with the function named in the loader error; file an issue with the named function.

The translation itself is host-portable (`core/common`, `<xyty/ConsolePaths.hpp>`) and covered by tests that run on Windows and Linux.

## Building

Xyty uses standard C++20 and can be built with any conforming compiler targeting 64-bit Windows. MSVC or `clang-cl` with the MSVC runtime is recommended for ABI compatibility and correct stack unwinding of diagnostic C++ exceptions through test app code.

Initialize dependencies with `git submodule update --init --recursive` before configuring CMake. Third-party libraries require a C compiler from the same toolchain as the C++ compiler.

Use the CMake presets to configure a build:

```
cmake --preset msvc-release      # Visual Studio 2022, x64
cmake --preset clang-cl          # clang-cl toolset
cmake --preset mingw             # MinGW-w64 with Ninja
cmake --build --preset msvc-release
ctest --preset msvc-release
```

Build options:

| Option | Default | Effect |
| --- | --- | --- |
| `XYTY_BUILD_RUNTIME` | `ON` on Windows | Windows runtime stack: system libraries, shader recompiler, graphics backends. |
| `XYTY_BUILD_TOOLS` | `ON` | Host tools such as `xyty_relink`. |

### Linux

The portable host tooling - the PE relinker, the console path translation and their tests, including the generated-code execution tests - builds and runs natively on Linux:

```
cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release
```

The full Windows runtime target cross-compiles from Linux with MinGW-w64:

```
cmake --preset linux-cross-mingw          # full runtime stack
cmake --preset linux-cross-mingw-tools    # tooling + xytyfile.dll only
```

The resulting Windows binaries run on Windows; running them under Wine is not covered by testing. The Windows x64 unwind replay tests build only on Windows.

### The D3D12 backend

The D3D12 backend uses Microsoft Agility SDK 1.614.1. CMake downloads the runtime package into `build/deps/agility`, verifies its checksums and copies the runtime beside the built libraries.

Unmodified executables require Windows Developer Mode for process-local SDK activation. Executables exporting SDK version 614 and a relative SDK path use that configuration directly.

`XYTY_REQUIRE_D3D12_VALIDATION=ON` enables the graphics validation test. It requires the Windows graphics debug tools, including `DXGIDebug.dll`. `XYTY_DXGI_DEBUG_LIBRARY` optionally supplies an application-local copy of that library.

## Continuous integration

The CI pipeline builds and tests every change on Windows (MSVC Debug and Release, clang-cl, MinGW-w64), on Linux (GCC and Clang host-tool builds with tests) and cross-compiles the Windows target from Linux. Tagged `v*` revisions publish a Windows runtime package through the release workflow.

## Disclaimer

The project is intended for interoperability, research and preservation. Application executables and data, firmware, cryptographic keys and proprietary console SDK libraries are not distributed with the project.

Users must supply their own application executables and data.

Xyty is an independent project and is not affiliated with, authorized or endorsed by Microsoft. Xbox is a trademark of Microsoft Corporation.

## License

This project is licensed under the [GNU General Public License version 2 only](LICENSE).
