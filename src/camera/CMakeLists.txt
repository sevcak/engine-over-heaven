add_library(oh_camera STATIC
    camera.cpp
    camera.hpp
    fly_camera_controller.cpp
    fly_camera_controller.hpp
)

set_property(TARGET oh_camera PROPERTY CXX_STANDARD 20)
target_include_directories(oh_camera PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_camera PUBLIC oh_glm SDL2::SDL2 oh_imgui)
target_link_libraries(oh_camera PRIVATE oh_warnings)
