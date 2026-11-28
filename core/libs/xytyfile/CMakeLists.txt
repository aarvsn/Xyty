cmake_minimum_required(VERSION 3.25)

xyty_add_system_library(xytyfile xytyfile.def)
target_sources(xytyfile PRIVATE src/Paths.cpp src/Exports.cpp)
target_link_libraries(xytyfile PRIVATE xyty_common)

if(BUILD_TESTING)
    # End-to-end translation test: loads xytyfile.dll with XYTY_PACKAGE_ROOT
    # pointed at a generated package fixture and calls the exported file
    # functions with `G:\` console paths, reproducing the first package
    # access of an unmodified executable (GetFileAttributesW).
    add_executable(xytyfile_tests tests/Main.cpp tests/Translation.cpp)
    target_link_libraries(xytyfile_tests PRIVATE xyty_test_support)
    set_target_properties(xytyfile_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${XYTY_RUNTIME_DIRECTORY}")
    xyty_add_compiler_runtime(xytyfile_tests)
    add_test(NAME libs.xytyfile COMMAND xytyfile_tests)
    set_tests_properties(libs.xytyfile PROPERTIES TIMEOUT 30)
endif()
