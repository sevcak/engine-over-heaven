#pragma once

/**
 * @file
 * The demo application run by `run_app()`: a fly camera, a list of glTF scenes to switch between,
 * and the debug windows.
 */

#include <SDL_events.h>
#include <camera/camera.hpp>
#include <camera/fly_camera_controller.hpp>
#include <core/types.hpp>
#include <engine/engine.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>
#include <scene/scene.hpp>

#include <vector>

struct DemoAppStats
{
    f32 scene_update_time { 0.0f };
};

struct DemoApp
{
    std::vector<SceneDefinition> scene_definitions;
    int current_scene_index { -1 };
    /** Set by the UI. Acted on once per frame, outside of the UI code. */
    int requested_scene_index { -1 };

    DemoAppStats stats;

    Camera main_camera = Camera();
    /** Attached to `main_camera` in `init()`. */
    FlyCameraController camera_controller;

    /**
     * @brief Sets up the list of scenes, places the camera and loads the first scene.
     *
     * @param engine The initialized engine.
     */
    void init(Engine &engine);

    /**
     * @brief Passes an SDL event to the camera controller.
     *
     * @param engine Unused.
     * @param event The event to handle.
     */
    void event(Engine &engine, const SDL_Event &event);

    /**
     * @brief Loads the scene requested in the UI, if any, and moves the camera.
     *
     * @param engine The engine to load the scene with.
     * @param frame_ctx Timing and drawable size of the current frame.
     * @return The camera and lighting to render the frame with.
     */
    FrameInputs update(Engine &engine, const FrameContext &frame_ctx);

    /**
     * @brief Builds the debug windows: stats, background effect, scene picker and cvar editor.
     *
     * @param engine The engine whose stats are shown and whose background effect is edited.
     */
    void ui(Engine &engine);

    /**
     * @brief Does nothing, since the demo owns no resources. Required by `Application`.
     *
     * @param engine Unused.
     */
    void shutdown(Engine &engine);
};