cmake_minimum_required(VERSION 3.25)

set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)

project(Xyty VERSION 1.0.0 LANGUAGES C CXX)

include(cmake/XytyOptions.cmake)

include(CTest)
include(cmake/XytyLibrary.cmake)

# Device backed tests cannot run where no Vulkan loader or adapter exists,
# which is the case on the Windows runners. Their binaries print the reason,
# so CTest records those runs as skipped rather than failed.
set(XYTY_VULKAN_SKIP_REGULAR_EXPRESSION "Vulkan loader:|Vulkan 1.2 is required|No Vulkan adapters are available|Create Vulkan instance failed with Vulkan result")

add_subdirectory(3rdparty)
include(cmake/OpusCompatibility.cmake)

add_subdirectory(core/common)
add_subdirectory(core/relinker)
if(XYTY_BUILD_TOOLS)
    add_subdirectory(tools/relinker)
endif()

if(XYTY_BUILD_RUNTIME)
    add_subdirectory(core/codecs)
    add_subdirectory(core/graphics)
    add_subdirectory(core/shader)
    add_subdirectory(core/libs)
    add_subdirectory(tools/shader)
elseif(WIN32)
    # Without the full runtime stack the console file translation library is
    # still built on Windows targets: it backs the relinker import
    # redirection, which is part of the portable tooling contract.
    add_subdirectory(core/libs)
endif()
