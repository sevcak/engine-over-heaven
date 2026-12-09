# Puts the files an Overheaven executable needs at run time next to it in the
# build tree, so it can be started from its output directory without an install
# step.

# oh_copy_runtime_files(<target>)
#
# Makes <target> get the files it needs at run time:
#   - Shaders: creates an oh_copy_shaders_<target> target that copies the
#     compiled SPIR-V from the oh_shaders target into
#     $<TARGET_FILE_DIR:target>/shaders, where the engine loads them from. It
#     has no outputs, so it runs on every build and copies only files that
#     changed, then deletes copies whose SPIR-V no longer exists in the
#     oh_shaders output (cmake/oh_prune_shaders.cmake). That keeps the copies
#     current after a shader-only edit, which a post-build step would miss
#     because <target> isn't relinked. It depends
#     on oh_shaders, so it copies only after compilation, and <target> depends
#     on it.
#   - DLLs: adds a post-build step that copies every DLL <target> links
#     against (from $<TARGET_RUNTIME_DLLS>) into $<TARGET_FILE_DIR:target>.
#     DLLs only change when <target> relinks, so post-build is enough. On
#     platforms without DLLs the list is empty.
#
# The oh_shaders target (cmake/overheaven_shaders.cmake) must be defined
# before this function is called.
#
#   target  An executable target, e.g. overheaven_demo.
function(oh_copy_runtime_files target)
  # Copy shaders.
  get_target_property(SHADERS_OUTPUT_DIR oh_shaders SHADERS_OUTPUT_DIR)

  add_custom_target(
    oh_copy_shaders_${target}
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${SHADERS_OUTPUT_DIR} $<TARGET_FILE_DIR:${target}>/shaders
    COMMAND ${CMAKE_COMMAND} -DSRC_DIR=${SHADERS_OUTPUT_DIR} -DDST_DIR=$<TARGET_FILE_DIR:${target}>/shaders
            -P ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/oh_prune_shaders.cmake
  )
  add_dependencies(oh_copy_shaders_${target} oh_shaders)
  add_dependencies(${target} oh_copy_shaders_${target})

  # Copy DLLs.
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy -t $<TARGET_FILE_DIR:${target}> $<TARGET_RUNTIME_DLLS:${target}> 
    COMMAND_EXPAND_LISTS
  )
endfunction()