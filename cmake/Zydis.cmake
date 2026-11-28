function(xyty_add_zydis)
    set(ZYDIS_BUILD_SHARED_LIB OFF)
    set(ZYDIS_BUILD_EXAMPLES OFF)
    set(ZYDIS_BUILD_TOOLS OFF)
    set(ZYDIS_BUILD_TESTS OFF)
    set(ZYDIS_BUILD_DOXYGEN OFF)
    set(ZYDIS_FEATURE_ENCODER OFF)
    set(ZYDIS_FEATURE_FORMATTER OFF)
    add_subdirectory("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../3rdparty/zydis" "${CMAKE_BINARY_DIR}/3rdparty/zydis" EXCLUDE_FROM_ALL)
    # Zydis is a C library: treat its headers as system includes so the
    # project's -Wpedantic (GCC and Clang) does not diagnose GNU extensions
    # such as flexible array members inside its public structures.
    foreach(target Zydis Zydis::Zydis zycore Zycore::Zycore)
        if(TARGET ${target})
            # Alias targets inherit the properties of their real target and
            # reject property updates of their own.
            get_target_property(aliasedTarget ${target} ALIASED_TARGET)
            if(aliasedTarget)
                continue()
            endif()
            get_target_property(interfaceIncludes ${target} INTERFACE_INCLUDE_DIRECTORIES)
            if(interfaceIncludes)
                set_target_properties(${target} PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${interfaceIncludes}")
            endif()
        endif()
    endforeach()
endfunction()
