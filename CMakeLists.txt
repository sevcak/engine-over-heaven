cmake_minimum_required (VERSION 3.26)

project ("engine_over_heaven")

find_package(Vulkan REQUIRED)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/overheaven_shaders.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/overheaven_runtime_files.cmake)

add_subdirectory(third_party)

if (PROJECT_IS_TOP_LEVEL)
  set (CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

add_subdirectory(src)

add_dependencies(oh_vulkan_renderer oh_shaders)