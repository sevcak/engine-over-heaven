add_library(oh_vulkan_renderer STATIC
    vk_renderer.cpp
    vk_renderer.hpp
    vk_descriptors.cpp
    vk_descriptors.hpp
    vk_frame.hpp
    vk_gpu_data.cpp
    vk_gpu_data.hpp
    vk_images.cpp
    vk_images.hpp
    vk_initializers.cpp
    vk_initializers.hpp
    vk_pipelines.cpp
    vk_pipelines.hpp
    vk_material_system.cpp
    vk_material_system.hpp
    vk_render_scene.cpp
    vk_render_scene.hpp
    vk_types.hpp
    vk_context.hpp
    vk_context.cpp
    vk_default_resources.cpp
    vk_default_resources.hpp
    vk_swapchain.hpp
    vk_swapchain.cpp
    passes/background_pass.hpp
    passes/background_pass.cpp
    passes/cull_pass.hpp
    passes/cull_pass.cpp
    passes/forward_pass.hpp
    passes/forward_pass.cpp
    vk_imgui.hpp
    vk_imgui.cpp
)

set_property(TARGET oh_vulkan_renderer PROPERTY CXX_STANDARD 20)
target_compile_definitions(oh_vulkan_renderer PUBLIC GLM_FORCE_DEPTH_ZERO_TO_ONE)
target_include_directories(oh_vulkan_renderer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(oh_vulkan_renderer PUBLIC
    oh_core
    oh_renderer
    oh_camera
    oh_vma
    oh_glm
    Vulkan::Vulkan
    fmt::fmt
    SDL2::SDL2
    oh_vkbootstrap
    oh_imgui
)
target_link_libraries(oh_vulkan_renderer PRIVATE oh_warnings)
