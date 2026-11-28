add_library(xyty_shader_arguments STATIC src/dxil/arguments/Plan.cpp src/dxil/arguments/RootPlan.cpp src/dxil/arguments/RootMatch.cpp src/dxil/arguments/Writer.cpp)
target_sources(xyty_shader_arguments PRIVATE src/dxil/arguments/Tables.cpp)

target_sources(xyty_shader_arguments PRIVATE src/dxil/arguments/native/Binding.cpp src/dxil/arguments/native/Writer.cpp)
target_sources(xyty_shader_arguments PRIVATE src/dxil/arguments/native/Serialized.cpp)
target_link_libraries(xyty_shader_arguments PUBLIC xyty_container xyty_commands xyty_options)
target_include_directories(xyty_shader_arguments PUBLIC include)
