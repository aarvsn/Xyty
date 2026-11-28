# Third-party dependencies.
#
# Zydis backs the PE relinker and is required on every host (Windows and
# Linux, native and cross-compiled). The remaining dependencies serve the
# Windows runtime stack and are only added when that stack is built.

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/Zydis.cmake")

xyty_add_zydis()

if(NOT XYTY_BUILD_RUNTIME)
    return()
endif()

function(xyty_add_opus)
    set(BUILD_TESTING OFF)
    set(OPUS_BUILD_TESTING OFF CACHE BOOL "" FORCE)
    set(OPUS_BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
    set(OPUS_BUILD_SHARED_LIBRARY OFF CACHE BOOL "" FORCE)
    set(OPUS_INSTALL_PKG_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
    set(OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
    add_subdirectory(opus)
endfunction()

xyty_add_opus()

function(xyty_add_libdeflate)
    set(LIBDEFLATE_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
    set(LIBDEFLATE_BUILD_GZIP OFF CACHE BOOL "" FORCE)
    set(LIBDEFLATE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(LIBDEFLATE_GZIP_SUPPORT OFF CACHE BOOL "" FORCE)
    add_subdirectory(libdeflate)
endfunction()

xyty_add_libdeflate()

function(xyty_add_zlib)
    set(ZLIB_BUILD_TESTING OFF CACHE BOOL "" FORCE)
    set(ZLIB_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(ZLIB_BUILD_STATIC ON CACHE BOOL "" FORCE)
    set(ZLIB_INSTALL OFF CACHE BOOL "" FORCE)
    # ZLIB_PREFIX only rewrites the generated zconf.h, which zlib itself and
    # every consumer bypass in favour of the source tree's copy, so a prefix
    # renames the archive's symbols without renaming the ones we call.
    set(ZLIB_PREFIX OFF CACHE STRING "" FORCE)
    set(ZLIB_CONF_WRITTEN OFF CACHE BOOL "" FORCE)
    add_subdirectory(zlib)
endfunction()

xyty_add_zlib()

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/FFmpeg.cmake")
add_subdirectory(Vulkan-Headers EXCLUDE_FROM_ALL)

function(xyty_add_glslang)
    set(BUILD_SHARED_LIBS OFF)
    set(BUILD_EXTERNAL OFF)
    set(GLSLANG_TESTS OFF)
    set(GLSLANG_ENABLE_INSTALL OFF)
    set(ENABLE_GLSLANG_BINARIES OFF)
    set(ENABLE_HLSL OFF)
    set(ENABLE_SPIRV ON)
    set(ENABLE_OPT OFF)
    add_subdirectory(glslang EXCLUDE_FROM_ALL)
endfunction()

xyty_add_glslang()

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/AddrLib.cmake")
xyty_add_addrlib()
