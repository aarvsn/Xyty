set(XYTY_DXGI_DEBUG_LIBRARY "" CACHE FILEPATH "Application-local Windows DXGI debug library")
if(XYTY_DXGI_DEBUG_LIBRARY)
    if(NOT EXISTS "${XYTY_DXGI_DEBUG_LIBRARY}" OR IS_DIRECTORY "${XYTY_DXGI_DEBUG_LIBRARY}")
        message(FATAL_ERROR "XYTY_DXGI_DEBUG_LIBRARY must name an existing DXGIDebug.dll")
    endif()
    add_custom_target(xyty_d3d12_debug_runtime
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${XYTY_RUNTIME_DIRECTORY}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${XYTY_DXGI_DEBUG_LIBRARY}" "${XYTY_RUNTIME_DIRECTORY}/DXGIDebug.dll"
        BYPRODUCTS "${XYTY_RUNTIME_DIRECTORY}/DXGIDebug.dll"
        VERBATIM
    )
    add_dependencies(d3d12_device_tests xyty_d3d12_debug_runtime)
endif()
