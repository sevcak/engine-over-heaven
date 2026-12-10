#pragma once

#include <filesystem>

#include "vk_renderer.hpp"
#include <camera/camera.hpp>
#include <camera/fly_camera_controller.hpp>
#include <renderer/frame_inputs.hpp>
#include <scene/scene.hpp>
#include <vector>

struct SDL_Window;

struct FrameStats
{
    f32 frametime { 0.0f };
    f32 scene_update_time { 0.0f };
    RenderStats render;
};

class Engine
{
public:
    bool _is_initialized { false };
    bool _stop_rendering { false };
    bool _resize_requested { false };

    FrameStats stats;

    /** Camera and lighting for the current frame. Filled by `update_scene()`, read by `draw()`. */
    FrameInputs frame_inputs;

    SDL_Window *_window { nullptr };

    /** Directory containing the executable, from `SDL_GetBasePath`. Runtime files such as the
     * shaders and imgui.ini are resolved relative to it. */
    std::filesystem::path _base_dir;

    VulkanRenderer renderer;

    std::vector<SceneDefinition> scene_definitions;
    int current_scene_index { -1 };
    /** Set by the UI. Acted on once per frame, outside of the UI code. */
    int requested_scene_index { -1 };

    Scene current_scene;

    RenderScene render_scene;

    Camera main_camera;
    FlyCameraController camera_controller;

    /**
     * @brief Creates the window and renderer, sets up the camera and loads the first scene.
     *
     * Registers the built-in scene definitions and loads `scene_definitions[0]`. Sets
     * `_is_initialized` on success, which `cleanup()` checks before tearing anything down.
     *
     * @param assets_path Directory holding the glTF assets the scene definitions refer to.
     */
    void init(std::filesystem::path assets_path);
    void cleanup();
    void run();
    void update_scene();
    /** Unloads the current scene, if any, and loads `scene_definitions[index]`. */
    void load_scene(int index);
};
