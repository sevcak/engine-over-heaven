add_library(oh_core STATIC
    cvars.cpp
    cvars.hpp
    string_utils.hpp
    types.hpp
)

set_property(TARGET oh_core PROPERTY CXX_STANDARD 20)
target_include_directories(oh_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(oh_core PUBLIC oh_glm SDL2::SDL2 oh_imgui oh_logger)
target_link_libraries(oh_core PRIVATE oh_warnings)
