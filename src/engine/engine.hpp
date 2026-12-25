#pragma once

#include <filesystem>

#include "vk_renderer.hpp"
#include <camera/camera.hpp>
#include <camera/fly_camera_controller.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>
#include <renderer/present_mode.hpp>
#include <scene/scene.hpp>

#include <SDL_events.h>
#include <chrono>
#include <concepts>
#include <cstdlib>
#include <optional>
#include <string>
#include <vector>

struct SDL_Window;

struct FrameStats
{
    f32 frametime { 0.0f };
    RenderStats render;
};

struct EngineConfig
{
    std::string title = "Engine Over Heaven";
    u32 width = 1280;
    u32 height = 720;
    bool resizable = true;
    bool start_fullscreen = false;
    PresentMode present_mode = PresentMode::Vsync;
    std::chrono::nanoseconds max_dt = std::chrono::milliseconds(100);
};

class Engine
{
public:
    Engine() = default;

    /** The engine's copy constructor and copy assignment operator are deleted.
     *
     * `Engine` uniquely owns OS and GPU resources, so a copy would leave two objects holding the
     * same resources.
     */

    Engine(const Engine &) = delete;
    Engine &operator=(const Engine &) = delete;

    bool _is_initialized { false };
    bool _stop_rendering { false };
    bool _resize_requested { false };
    bool quit_requested { false };

    FrameStats stats;

    std::chrono::steady_clock::time_point previous_frame_start;
    std::chrono::nanoseconds elapsed { 0 };
    u64 frame_index { 0 };

    std::chrono::nanoseconds max_dt { std::chrono::milliseconds(100) };

    SDL_Window *_window { nullptr };

    /** Directory containing the executable, from `SDL_GetBasePath`. Runtime files such as the
     * shaders and imgui.ini are resolved relative to it. */
    std::filesystem::path _base_dir;

    VulkanRenderer renderer;

    Scene current_scene;

    RenderScene render_scene;

    /**
     * @brief Creates the window and the renderer.
     *
     * Does not load a scene; the caller does that afterwards with `load_scene()`. Sets
     * `_is_initialized` at the end, which `cleanup()` checks before tearing anything down.
     *
     * @param config The engine configuration.
     */
    void init(const EngineConfig &config);

    /**
     * @brief Starts the engine's clock.
     *
     * Call once, right before the main application loop, so initialization time doesn't count
     * toward the first frame's `dt`.
     */
    void start_clock();

    /**
     * @brief Waits for the GPU to go idle, then destroys the scene, the renderer and the window.
     *
     * Does nothing if `init()` hasn't completed. Call at most once, since it doesn't reset
     * `_is_initialized`.
     */
    void cleanup();

    /**
     * @brief Polls for a new SDL event.
     *
     * Handles the events the engine cares about (quit, minimize, restore, resize) and forwards
     * every event to ImGui before returning it. Call in a loop until it returns `std::nullopt`.
     *
     * @return The new event, or `std::nullopt` if there is no new event.
     */
    [[nodiscard]] std::optional<SDL_Event> poll_event();

    /**
     * @brief Begins a new frame.
     *
     * Applies a pending swapchain resize and advances the clock and the frame index. While the
     * window is minimized, sleeps briefly instead, so the main loop doesn't spin.
     *
     * @return The new frame context, or `std::nullopt` if there is no new frame (e.g. the window is
     *         minimized).
     */
    [[nodiscard]] std::optional<FrameContext> begin_frame();

    /**
     * @brief Initializes the ImGui context for the current frame.
     */
    void begin_ui();

    /**
     * @brief Renders and presents the current frame, then updates `stats.frametime`.
     *
     * Must come after `begin_ui()`, even if the frame has no UI, because it always finalizes and
     * draws the ImGui frame. Requests a swapchain resize for the next `begin_frame()` if the
     * swapchain is out of date.
     *
     * @param frame_inputs The camera and lighting for the current frame.
     */
    void end_frame(const FrameInputs &frame_inputs);

    /**
     * @brief Unloads the current scene, if any, and loads `scene`.
     *
     * Blocks until the GPU is idle and the new scene is uploaded.
     *
     * @param scene The files and root transforms to load.
     */
    void load_scene(const SceneDefinition &scene);

    /**
     * @brief Reports whether the UI is capturing the mouse this frame, so gameplay should ignore
     * mouse input.
     *
     * @return True if the cursor is over a UI window or a UI widget is being dragged, false
     * otherwise.
     */
    [[nodiscard]] bool ui_captures_mouse() const;

    /**
     * @brief Reports whether the UI is capturing the keyboard this frame, so gameplay should ignore
     * keyboard input.
     *
     * @return True if a UI widget is taking keyboard input (e.g. an active text field), false
     * otherwise.
     */
    [[nodiscard]] bool ui_captures_keyboard() const;

    /** Makes `run_app()` leave its main loop once the current frame is done. */
    void request_quit();

    /** Waits for the GPU to finish all work and the device to go idle. */
    void wait_idle();
};

/**
 * The callbacks `run_app()` needs from an application. Checked at compile time, so there is no base
 * class to derive from. `run_app()` documents when each one is called.
 */
template <typename App>
concept Application =
    requires(App &app, Engine &engine, const SDL_Event &event, const FrameContext &frame_ctx) {
        { app.init(engine) } -> std::same_as<void>;
        { app.event(engine, event) } -> std::same_as<void>;
        { app.update(engine, frame_ctx) } -> std::same_as<FrameInputs>;
        { app.ui(engine) } -> std::same_as<void>;
        { app.shutdown(engine) } -> std::same_as<void>;
    };

/**
 * @brief Runs an application from engine startup to shutdown.
 *
 * Initializes the engine, calls `app.init()`, then loops until a quit is requested. Each iteration
 * calls `app.event()` for every pending event, then `app.update()` and `app.ui()`, and renders the
 * frame with the inputs `app.update()` returned. While the window is minimized, only events are
 * delivered. The GPU is idle when `app.shutdown()` is called, and the engine is destroyed after it.
 *
 * @tparam App The application type.
 * @param config The engine configuration.
 * @param app The application to run.
 * @return `EXIT_SUCCESS`. Fatal errors abort the program instead of returning.
 */
template <Application App>
int run_app(const EngineConfig &config, App &app)
{
    Engine engine;
    engine.init(config);
    app.init(engine);

    engine.start_clock();
    while (!engine.quit_requested) {
        while (const std::optional<SDL_Event> event = engine.poll_event()) {
            app.event(engine, *event);
        }

        const auto frame_ctx = engine.begin_frame();
        if (!frame_ctx) {
            continue;
        }

        const auto frame_inputs = app.update(engine, *frame_ctx);

        engine.begin_ui();
        app.ui(engine);

        engine.end_frame(frame_inputs);
    }

    engine.wait_idle();
    app.shutdown(engine);
    engine.cleanup();

    return EXIT_SUCCESS;
}
