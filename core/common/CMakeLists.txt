if(WIN32)
    set(XYTY_EXECUTABLE_MEMORY_SOURCE src/platform/ExecutableMemoryWindows.cpp)
else()
    set(XYTY_EXECUTABLE_MEMORY_SOURCE src/platform/ExecutableMemoryPosix.cpp)
endif()

add_library(xyty_common STATIC src/Unimplemented.cpp "${XYTY_EXECUTABLE_MEMORY_SOURCE}")
target_include_directories(xyty_common PUBLIC include)
target_link_libraries(xyty_common PUBLIC xyty_options)

if(BUILD_TESTING)
    add_library(xyty_test_support INTERFACE)
    target_include_directories(xyty_test_support INTERFACE tests/include)
    target_link_libraries(xyty_test_support INTERFACE xyty_options)

    # The common tests cover the console path translation and the executable
    # memory helper; both are host-portable and run on Windows and Linux.
    add_executable(common_tests tests/Main.cpp tests/ConsolePaths.cpp tests/ExecutableMemory.cpp)
    target_link_libraries(common_tests PRIVATE xyty_common)
    set_target_properties(common_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${XYTY_RUNTIME_DIRECTORY}")
    add_test(NAME common.paths COMMAND common_tests)
    set_tests_properties(common.paths PROPERTIES TIMEOUT 15)
endif()
