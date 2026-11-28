# Xyty build options and target validation.
#
# Xyty targets 64-bit Windows for the runtime components (the Xbox Series X|S
# compatibility libraries and the D3D12 backend). The portable host tooling -
# the PE relinker, the console path translation and their tests - builds and
# runs natively on Windows and Linux, which keeps the relinker testable in CI
# on both platforms. Producing the full Windows runtime from a Linux host is
# supported through the MinGW-w64 toolchain file in cmake/toolchains.

if(NOT WIN32 AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "Xyty requires Windows or Linux")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Xyty requires an x64 target")
endif()

include(CheckCXXSourceCompiles)
check_cxx_source_compiles([=[
    #if defined(_M_ARM64EC) || (!defined(_M_X64) && !defined(__x86_64__))
    #error Xyty requires an x64 target
    #endif
    int main() {}
]=] XYTY_TARGET_IS_X64)
if(NOT XYTY_TARGET_IS_X64)
    message(FATAL_ERROR "Xyty requires an x64 target")
endif()

# Runtime stack: the Xbox system libraries, the shader recompiler and the
# graphics backends. Only meaningful for Windows targets (native or MinGW
# cross-compiled); forced off elsewhere.
option(XYTY_BUILD_RUNTIME "Build the Windows runtime stack (system libraries, shader, graphics)" "${WIN32}")

# Host tools such as xyty_relink. Portable across supported hosts.
option(XYTY_BUILD_TOOLS "Build the host tools (xyty_relink, xyty_shader)" ON)

if(NOT WIN32 AND XYTY_BUILD_RUNTIME)
    set(XYTY_BUILD_RUNTIME OFF CACHE BOOL "Build the Windows runtime stack" FORCE)
    message(STATUS "Xyty: the Windows runtime stack requires a Windows target; building host tooling only")
endif()

add_library(xyty_options INTERFACE)
target_compile_features(xyty_options INTERFACE cxx_std_20)
if(MSVC)
    target_compile_options(xyty_options INTERFACE /W4 /WX /permissive- /EHsc- /Zc:__cplusplus /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xyty_options INTERFACE -Wall -Wextra -Wpedantic -Werror -fexceptions)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        # libstdc++ inlines these checks into vector and copy intrinsics and
        # reports false positives at -O3, so keep them visible but not fatal.
        target_compile_options(xyty_options INTERFACE -Wno-error=stringop-overflow -Wno-error=stringop-overread -Wno-error=array-bounds)
    endif()
endif()
set(CMAKE_CXX_EXTENSIONS OFF)

# Generated version header. Every target links xyty_options, so the generated
# include directory is attached here once.
configure_file("${CMAKE_CURRENT_LIST_DIR}/Version.hpp.in" "${CMAKE_BINARY_DIR}/generated/xyty/Version.hpp" @ONLY)
target_include_directories(xyty_options INTERFACE "${CMAKE_BINARY_DIR}/generated")

# Multi-config generators (Visual Studio) append the configuration name to
# the runtime output directory; single-config generators (Ninja, Makefiles)
# do not, so the path stays stable for scripts and CI.
if(CMAKE_CONFIGURATION_TYPES)
    set(XYTY_RUNTIME_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")
else()
    set(XYTY_RUNTIME_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()
