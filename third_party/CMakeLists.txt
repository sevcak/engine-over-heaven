find_package(Vulkan REQUIRED)

# Targets wrapping vendored sources are prefixed with oh_ so they never clash with targets of the
# project embedding the engine.
add_library(oh_vkbootstrap STATIC)
add_library(oh_glm INTERFACE)
add_library(oh_vma INTERFACE)

add_library(oh_stb_image INTERFACE)

# Subprojects define their own target names, which we can't rename without editing them. If the
# embedding project already added one of them (before adding the engine), reuse its copy instead:
# linking two copies of the same library into one binary would break anyway.
if(NOT TARGET fastgltf::fastgltf)
  add_subdirectory(fastgltf SYSTEM)
endif()

if(NOT TARGET fmt::fmt)
  add_subdirectory(fmt EXCLUDE_FROM_ALL SYSTEM)
endif()

if(NOT TARGET SDL2::SDL2)
  # SDL otherwise adds a generic "uninstall" target, which clashes with many other projects.
  set(SDL2_DISABLE_UNINSTALL ON CACHE BOOL "Disable SDL's uninstall target")
  set(SDL_TEST OFF CACHE BOOL "Build the SDL2_test library")
  add_subdirectory(SDL EXCLUDE_FROM_ALL SYSTEM)
endif()

target_sources(oh_vkbootstrap PRIVATE 
  vkbootstrap/VkBootstrap.h
  vkbootstrap/VkBootstrap.cpp
  )

target_include_directories(oh_vkbootstrap SYSTEM PUBLIC vkbootstrap)
target_link_libraries(oh_vkbootstrap PUBLIC Vulkan::Vulkan $<$<BOOL:UNIX>:${CMAKE_DL_LIBS}>)
set_property(TARGET oh_vkbootstrap PROPERTY CXX_STANDARD 20)

#both vma and glm and header only libs so we only need the include path
target_include_directories(oh_vma SYSTEM INTERFACE vma)

target_include_directories(oh_glm SYSTEM INTERFACE glm)

#add_library(sdl2 INTERFACE)

#target_include_directories(sdl2 INTERFACE $ENV{VULKAN_SDK}/Include/SDL2 )
#target_link_directories(sdl2 INTERFACE $ENV{VULKAN_SDK}/Lib )

#target_link_libraries(sdl2 INTERFACE SDL2 SDL2main)

add_library(oh_imgui STATIC)

target_include_directories(oh_imgui SYSTEM PUBLIC imgui)

target_sources(oh_imgui PRIVATE 
  imgui/imgui.h
  imgui/imgui.cpp

  imgui/imgui_demo.cpp
  imgui/imgui_draw.cpp
  imgui/imgui_widgets.cpp
  imgui/imgui_tables.cpp
  imgui/imgui_impl_vulkan.cpp
  imgui/imgui_impl_sdl2.cpp
  )

target_link_libraries(oh_imgui PUBLIC Vulkan::Vulkan SDL2::SDL2)

target_include_directories(oh_stb_image SYSTEM INTERFACE stb_image)
