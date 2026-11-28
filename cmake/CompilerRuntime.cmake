include_guard(GLOBAL)

# MinGW builds ship the GCC runtime beside the produced binaries so their
# C++ exceptions unwind through the console executables with the expected
# ABI. Distributions that cross-compile without distributing the runtime
# DLLs (Debian's mingw-w64 packages, for example) fall back to linking the
# runtime statically, which keeps single-image targets such as the host
# tools self-contained.
function(xyty_add_compiler_runtime target)
    if(NOT MINGW OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        return()
    endif()
    if(NOT TARGET xyty_compiler_runtime)
        get_filename_component(compilerDirectory "${CMAKE_CXX_COMPILER}" DIRECTORY)
        set(xyty_runtime_dlls_available ON)
        foreach(runtime IN ITEMS libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll)
            if(NOT IS_ABSOLUTE "${compilerDirectory}/${runtime}" OR NOT EXISTS "${compilerDirectory}/${runtime}")
                set(xyty_runtime_dlls_available OFF)
            endif()
        endforeach()
        if(xyty_runtime_dlls_available)
            add_custom_target(xyty_compiler_runtime COMMAND "${CMAKE_COMMAND}" -E make_directory "${XYTY_RUNTIME_DIRECTORY}" VERBATIM)
            foreach(runtime IN ITEMS libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll)
                add_custom_command(TARGET xyty_compiler_runtime POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${compilerDirectory}/${runtime}" "${XYTY_RUNTIME_DIRECTORY}" BYPRODUCTS "${XYTY_RUNTIME_DIRECTORY}/${runtime}" VERBATIM)
            endforeach()
        else()
            # No runtime DLLs to distribute: the runtime must be linked into
            # every target. MSYS2 and other full MinGW environments provide
            # the DLLs and take the shared path above, which the Windows
            # runtime stack requires for cross-library exception unwinding.
            message(STATUS "Xyty: MinGW runtime DLLs were not found beside the compiler; linking the GCC runtime statically")
            add_custom_target(xyty_compiler_runtime COMMAND "${CMAKE_COMMAND}" -E make_directory "${XYTY_RUNTIME_DIRECTORY}" VERBATIM)
            set(XYTY_STATIC_GCC_RUNTIME ON CACHE INTERNAL "Link the GCC runtime statically")
        endif()
    endif()
    if(XYTY_STATIC_GCC_RUNTIME)
        target_link_options(${target} PRIVATE -static)
    endif()
    add_dependencies(${target} xyty_compiler_runtime)
endfunction()
