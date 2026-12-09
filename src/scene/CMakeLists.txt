add_library(oh_scene STATIC
    scene.cpp
    scene.hpp
)

set_property(TARGET oh_scene PROPERTY CXX_STANDARD 20)
target_include_directories(oh_scene PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_scene PUBLIC oh_vulkan_renderer oh_assets)
target_link_libraries(oh_scene PRIVATE oh_warnings)
