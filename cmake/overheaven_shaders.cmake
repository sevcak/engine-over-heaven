find_program(GLSL_VALIDATOR glslangValidator REQUIRED HINTS /usr/bin /usr/local/bin $ENV{VULKAN_SDK}/Bin/ $ENV{VULKAN_SDK}/Bin32/)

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
    set(DEPFILE_PATH "${SHADERS_OUTPUT_DIR}/${FILE_NAME}.depfile")
    message(STATUS ${GLSL})
    # Embed debug info so RenderDoc shows source lines. This uses -g rather than -gVS because
    # glslang 16.6 attaches struct members from #included files to the main file's DebugSource,
    # which fails spirv-val and therefore the validation layers.
    add_custom_command(
        OUTPUT ${SPIRV}
        COMMAND ${GLSL_VALIDATOR} -V --target-env vulkan1.3 "$<$<CONFIG:Debug,RelWithDebInfo>:-g>"
                ${GLSL} -o ${SPIRV} --depfile ${DEPFILE_PATH}
        DEPFILE ${DEPFILE_PATH}
        DEPENDS ${GLSL}
        COMMAND_EXPAND_LISTS)
    list(APPEND SPIRV_BINARY_FILES ${SPIRV})
endforeach(GLSL)

add_custom_target(
    oh_shaders
    DEPENDS ${SPIRV_BINARY_FILES}
)

set_target_properties(oh_shaders PROPERTIES SHADERS_OUTPUT_DIR ${SHADERS_OUTPUT_DIR})
