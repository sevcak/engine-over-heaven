add_library(oh_scene INTERFACE
    scene.hpp
    handles.hpp
    instance.hpp
)

target_include_directories(oh_scene INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_scene INTERFACE oh_vulkan_renderer oh_assets)
