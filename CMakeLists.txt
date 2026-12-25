cmake_minimum_required (VERSION 3.26)

project ("engine_over_heaven")

# On for the engine's own builds. Off when a game embeds the engine, so a newer compiler that adds
# warnings doesn't break the game's build of the engine.
option(OVERHEAVEN_WARNINGS_AS_ERRORS "Treat warnings in the engine's own code as errors." ${PROJECT_IS_TOP_LEVEL})

find_package(Vulkan REQUIRED)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/overheaven_shaders.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/overheaven_runtime_files.cmake)

add_subdirectory(third_party)

if (PROJECT_IS_TOP_LEVEL)
  set (CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

add_subdirectory(src)

if (PROJECT_IS_TOP_LEVEL)
  add_subdirectory(apps/demo)
  add_subdirectory(tests)
endif()