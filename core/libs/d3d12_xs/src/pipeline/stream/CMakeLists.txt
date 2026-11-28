add_library(xyty_pipeline_stream STATIC Parser.cpp Schema.cpp Compute.cpp Graphics.cpp Defaults.cpp)
target_link_libraries(xyty_pipeline_stream PUBLIC xyty_common)
