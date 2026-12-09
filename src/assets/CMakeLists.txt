add_library(oh_assets STATIC
    gltf_loader.cpp
    gltf_loader.hpp
    gltf_image_usage.hpp
    gltf_image_usage.cpp
)

set_property(TARGET oh_assets PROPERTY CXX_STANDARD 20)
target_include_directories(oh_assets PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_assets PUBLIC oh_vulkan_renderer oh_logger PRIVATE fastgltf::fastgltf oh_stb_image)
target_link_libraries(oh_assets PRIVATE oh_warnings)
