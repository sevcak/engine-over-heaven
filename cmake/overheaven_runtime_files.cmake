# Puts the files an Overheaven executable needs at run time next to it in the
# build tree, so it can be started from its output directory without an install
# step.

# oh_copy_runtime_files(<target>)
#
# Adds post-build steps to <target> that copy:
#   - the compiled SPIR-V shaders from the oh_shaders target into
#     $<TARGET_FILE_DIR:target>/shaders, where the engine loads them from;
#   - every DLL that <target> links against (from $<TARGET_RUNTIME_DLLS>) into
#     $<TARGET_FILE_DIR:target>. On platforms without DLLs this list is empty.
#
# It also makes <target> depend on oh_shaders, so the shaders are compiled
# before they are copied. The oh_shaders target (cmake/overheaven_shaders.cmake)
# must be defined before this function is called.
#
#   target  An executable target, e.g. overheaven_demo.
function(oh_copy_runtime_files target)
  # Copy shaders.
  get_target_property(SHADERS_OUTPUT_DIR oh_shaders SHADERS_OUTPUT_DIR)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${SHADERS_OUTPUT_DIR} $<TARGET_FILE_DIR:${target}>/shaders
    COMMAND_EXPAND_LISTS
  )
  add_dependencies(${target} oh_shaders)

  # Copy DLLs.
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy -t $<TARGET_FILE_DIR:${target}> $<TARGET_RUNTIME_DLLS:${target}> 
    COMMAND_EXPAND_LISTS
  )
endfunction()