add_library(oh_engine STATIC
    engine.cpp
    engine.hpp
)
add_library(overheaven::engine ALIAS oh_engine)

set_property(TARGET oh_engine PROPERTY CXX_STANDARD 20)
target_include_directories(oh_engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(oh_engine PUBLIC oh_logger oh_core oh_camera oh_vulkan_renderer oh_scene)
target_link_libraries(oh_engine PRIVATE oh_warnings)
