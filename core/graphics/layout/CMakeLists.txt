add_library(xyty_texture_layout STATIC src/Format.cpp src/Description.cpp src/Swizzle.cpp src/Surface.cpp)
target_link_libraries(xyty_texture_layout PUBLIC xyty_address xyty_options)
target_include_directories(xyty_texture_layout PUBLIC include)
