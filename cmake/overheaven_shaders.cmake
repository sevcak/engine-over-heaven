find_program(GLSL_VALIDATOR glslangValidator HINTS /usr/bin /usr/local/bin $ENV{VULKAN_SDK}/Bin/ $ENV{VULKAN_SDK}/Bin32/)

set(SHADERS_SOURCE_DIR "${PROJECT_SOURCE_DIR}/shaders")
set(SHADERS_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders")

file(GLOB_RECURSE GLSL_SOURCE_FILES
    "${SHADERS_SOURCE_DIR}/*.frag"
    "${SHADERS_SOURCE_DIR}/*.vert"
    "${SHADERS_SOURCE_DIR}/*.comp"
)

foreach(GLSL ${GLSL_SOURCE_FILES})
    message(STATUS "BUILDING SHADER")
    get_filename_component(FILE_NAME ${GLSL} NAME)
    set(SPIRV "${SHADERS_OUTPUT_DIR}/${FILE_NAME}.spv")
    message(STATUS ${GLSL})
    add_custom_command(
        OUTPUT ${SPIRV}
        COMMAND ${GLSL_VALIDATOR} -V ${GLSL} -o ${SPIRV}
        DEPENDS ${GLSL})
    list(APPEND SPIRV_BINARY_FILES ${SPIRV})
endforeach(GLSL)

add_custom_target(
    overheaven_shaders
    DEPENDS ${SPIRV_BINARY_FILES}
)

set_target_properties(overheaven_shaders PROPERTIES sSHADERS_OUTPUT_DIR ${SHADERS_OUTPUT_DIR})

function(oh_copy_shaders target)
  get_target_property(SHADERS_OUTPUT_DIR overheaven_shaders SHADERS_OUTPUT_DIR)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${SHADERS_OUTPUT_DIR} $<TARGET_FILE_DIR:${target}>/shaders
  )
  add_dependencies(${target} overheaven_shaders)
endfunction()
