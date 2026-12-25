# API-agnostic renderer interface: the types game code exchanges with the renderer, and helpers to
# fill them. Header-only, and depends on nothing but GLM, so including it never drags in Vulkan, VMA
# or ImGui.
add_library(oh_renderer INTERFACE
    frame_inputs.hpp
    present_mode.hpp
    frame_context.hpp
    projection.hpp
)
target_include_directories(oh_renderer INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_renderer INTERFACE oh_glm)

add_subdirectory(vulkan)
