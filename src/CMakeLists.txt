# Warnings enforced on the engine's own code. Linked PRIVATE so projects embedding the engine
# don't inherit them; third-party headers are excluded by being SYSTEM includes. Only
# OVERHEAVEN_WARNINGS_AS_ERRORS turns them into errors.
add_library(oh_warnings INTERFACE)
target_compile_options(oh_warnings INTERFACE
    $<$<CXX_COMPILER_ID:Clang,GNU>:-Wall -Wextra -Wold-style-cast -Wno-missing-field-initializers>)
if (OVERHEAVEN_WARNINGS_AS_ERRORS)
    target_compile_options(oh_warnings INTERFACE $<$<CXX_COMPILER_ID:Clang,GNU>:-Werror>)
endif()

add_subdirectory(logger)
add_subdirectory(core)
add_subdirectory(camera)
add_subdirectory(renderer)
add_subdirectory(assets)
add_subdirectory(scene)
add_subdirectory(engine)

if (PROJECT_IS_TOP_LEVEL)
    add_executable(overheaven_demo main.cpp)

    oh_copy_runtime_files(overheaven_demo)

    set(DEMO_ASSETS_DIR "${PROJECT_SOURCE_DIR}/assets")
    target_compile_definitions(overheaven_demo PRIVATE ASSETS_PATH="${DEMO_ASSETS_DIR}")

    set_property(TARGET overheaven_demo PROPERTY CXX_STANDARD 20)
    target_include_directories(overheaven_demo PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(overheaven_demo PRIVATE overheaven::engine oh_warnings)

    target_precompile_headers(overheaven_demo PRIVATE <optional> <vector> <memory> <string> <unordered_map> <glm/mat4x4.hpp> <glm/vec4.hpp> <vulkan/vulkan.h>)
endif()