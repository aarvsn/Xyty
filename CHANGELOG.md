# Changelog

## v1.0.0

First release under the Xyty name. Xyty continues the AnyBox compatibility
layer for running Xbox Series X|S executables natively on Windows, as part of
the AnyPS5 ecosystem.

### Console path translation (fixes the `G:\` package access failure)

Unmodified executables address their package through console drive letters;
the first package access is typically `GetFileAttributesW` on a `G:\<file>`
path. Host Windows has no `G:` drive, so the call failed and the executable
stopped at its own breakpoint (`int 3`). Working around the failure with
`subst` is per-session and collides with real drives, and a library named
like an API set beside the executable cannot serve those imports because
Windows resolves API set names itself.

The fix ships in two cooperating pieces:

- The relinker rewrites import and delay-import descriptor names that start
  with `api-ms-win-core-file` to `xytyfile.dll`, in place, leaving all
  address and lookup tables untouched. `xyty_relink` does this by default;
  `--no-file-redirects` restores the previous behavior.
- The new `xytyfile.dll` system library exports the file API surface,
  translates console paths to host paths, and delegates to the real Windows
  file functions. `G:\` maps to the package root - the directory of the main
  executable - configurable with `XYTY_PACKAGE_ROOT`; extra or replacement
  console drives map with `XYTY_DRIVE_<A..Z>`. `GetLogicalDrives` and
  `GetLogicalDriveStrings` report the console drive view instead of the host
  layout.

### Linux support

- The portable host tooling - the PE relinker, the console path translation
  and their tests - builds and runs natively on Linux. `cmake --preset
  linux-release` configures it; the execution tests use the new portable
  `Xyty::Platform::ExecutableMemory` helper instead of direct VirtualAlloc
  calls, and the Windows x64 unwind replay tests stay on Windows.
- The full Windows runtime target cross-compiles from Linux with the
  MinGW-w64 toolchain: `cmake --preset linux-cross-mingw`. The light
  variant `linux-cross-mingw-tools` builds the tooling plus `xytyfile.dll`
  without the graphics and shader stack.
- `XYTY_BUILD_RUNTIME` (default on Windows) controls the Windows runtime
  stack; `XYTY_BUILD_TOOLS` (default on) controls the host tools.

### Build and CI improvements

- Version bumped to 1.0.0 with a generated `xyty/Version.hpp`; `xyty_relink`
  reports its version in every run.
- CMake presets for MSVC Debug/Release, clang-cl, MinGW-w64, native Linux
  and the two cross-compilation modes; runtime output directory handling
  fixed for single-config generators.
- New CI pipeline: Windows (MSVC Debug/Release, clang-cl, MinGW-w64), Linux
  (GCC, Clang) with tests, and a Linux cross-compilation job; release
  workflow publishing tagged `v*` builds; Dependabot for the workflow
  actions.
- The third-party dependency graph is now demand-driven: Zydis (relinker)
  is required on every host, the runtime dependencies are only configured
  when the runtime stack is built.

### Rename

The project, namespaces (`Xyty`), CMake targets and functions (`xyty_*`),
include paths (`<xyty/...>`), macros (`XYTY_*`) and exported helper symbols
(`XytyAcquirePhysicalPages`, ...) were renamed from AnyBox to Xyty. The
AnyPS5 ecosystem references and submodule layout are unchanged.
