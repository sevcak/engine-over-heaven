# Warnings enforced on the engine's own code. Linked PRIVATE so projects embedding the engine
# don't inherit them; third-party headers are excluded by being SYSTEM includes. Only
# OVERHEAVEN_WARNINGS_AS_ERRORS turns them into errors.
add_library(oh_warnings INTERFACE)
target_compile_options(oh_warnings INTERFACE
    $<$<CXX_COMPILER_ID:Clang,GNU>:-Wall -Wextra -Wold-style-cast -Wno-missing-field-initializers>)
# Reports doc comments that name a parameter that doesn't exist. GCC has no equivalent.
target_compile_options(oh_warnings INTERFACE $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wdocumentation>)
# Makes GLM's size-changing conversions explicit, so passing a vec4 as a vec3 doesn't compile. Kept
# here instead of on oh_glm so it doesn't restrict the code of projects embedding the engine.
target_compile_definitions(oh_warnings INTERFACE GLM_FORCE_EXPLICIT_CTOR)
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
