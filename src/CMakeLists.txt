add_subdirectory(logger)
add_subdirectory(core)
add_subdirectory(camera)
add_subdirectory(renderer/vulkan)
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
    target_link_libraries(overheaven_demo PRIVATE overheaven::engine)

    target_precompile_headers(overheaven_demo PRIVATE <optional> <vector> <memory> <string> <unordered_map> <glm/mat4x4.hpp> <glm/vec4.hpp> <vulkan/vulkan.h>)
endif()