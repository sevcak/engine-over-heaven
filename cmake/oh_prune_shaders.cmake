# Script mode (cmake -P): deletes every file in DST_DIR that has no counterpart
# in SRC_DIR, so removed or renamed shaders don't linger next to an executable.
#
#   SRC_DIR  Directory holding the current compiled SPIR-V.
#   DST_DIR  Directory holding the copies to prune.

file(GLOB SRC_FILES RELATIVE "${SRC_DIR}" "${SRC_DIR}/*")
file(GLOB DST_FILES RELATIVE "${DST_DIR}" "${DST_DIR}/*")
foreach(FILE IN LISTS DST_FILES)
    if(NOT FILE IN_LIST SRC_FILES)
        file(REMOVE "${DST_DIR}/${FILE}")
    endif()
endforeach()
