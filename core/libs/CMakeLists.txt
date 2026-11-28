add_custom_target(libs)

# xytyfile backs the relinker import redirection on every Windows target and
# belongs to the base tooling contract, not the runtime stack.
add_subdirectory(xytyfile)

if(XYTY_BUILD_RUNTIME)
    add_subdirectory(AcpHal)
    add_subdirectory(chad)
    add_subdirectory(d3d12_xs)
    add_subdirectory(xapu)
    add_subdirectory(xg_xs)
    add_subdirectory(xmem)
    add_subdirectory(XCRDAPI)
endif()
