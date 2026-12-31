#pragma once

/**
 * @file
 * The engine's entry point for applications: `Engine` and its configuration and stats, the
 * `Application` concept an application must satisfy, and `run_app()`, which runs the main loop.
 */

#include <filesystem>

#include "vk_renderer.hpp"
#include <assets/gltf_loader.hpp>
#include <core/types.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>
#include <renderer/present_mode.hpp>
#include <scene/handles.hpp>
#include <scene/instance.hpp>
#include <scene/scene.hpp>

#include <SDL_events.h>
#include <chrono>
#include <concepts>
#include <cstdlib>
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct SDL_Window;

/** Performance measurements of the last frame, for display in the UI. Updated by `end_frame()`. */
struct FrameStats
{
    /**
     * CPU wall-clock time from `begin_frame()` to the end of `end_frame()`, in milliseconds.
     * Includes waiting for the GPU and the swapchain, but not event polling. Not clamped to
     * `max_dt`.
     */
    f32 frametime { 0.0f };
    /** Triangle and draw call counts, and draw timing, filled by the renderer. */
    RenderStats render;
};

/** Startup settings for the engine. Read once by `Engine::init()`, so later changes do nothing. */
struct EngineConfig
{
    /** Window title, in UTF-8. */
    std::string title = "Engine Over Heaven";
    /** Initial width of the windowed-mode window, in SDL screen coordinates. */
    u32 width = 1280;
    /** Initial height of the windowed-mode window, in SDL screen coordinates. */
    u32 height = 720;
    /** Whether the user can resize the window. */
    bool resizable = true;
    /** Start in borderless fullscreen at the desktop resolution, ignoring `width` and `height`. */
    bool start_fullscreen = false;
    /** How frames are presented. Falls back to `Vsync` if the device doesn't support the mode. */
    PresentMode present_mode = PresentMode::Vsync;
    /**
     * Upper limit for `FrameContext::dt`, in any `std::chrono` duration that converts to
     * nanoseconds. Keeps a hitch from turning into one huge simulation step.
     */
    std::chrono::nanoseconds max_dt = std::chrono::milliseconds(100);
};

/**
 * Owns the window, the renderer and the loaded scene, and drives the frame: events, clock, UI and
 * rendering. Most applications don't create one, but get it from `run_app()`.
 *
 * Members with a leading underscore are internal to the engine.
 */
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

    /** Set at the end of `init()`. */
    bool _is_initialized { false };
    /** True while the window is minimized. `begin_frame()` then returns no frame. */
    bool _stop_rendering { false };
    /** Makes the next `begin_frame()` resize the renderer to the window's drawable size. */
    bool _resize_requested { false };
    /** Set by `request_quit()` or when the user closes the window. Ends the `run_app()` loop. */
    bool quit_requested { false };

    /** Measurements of the last finished frame. */
    FrameStats stats;

    /** When the most recent frame began, or when `start_clock()` ran if there was none yet. */
    std::chrono::steady_clock::time_point previous_frame_start;
    /** Application time in nanoseconds: the sum of every frame's clamped `dt`. */
    std::chrono::nanoseconds elapsed { 0 };
    /** Number of frames begun so far, which is also the index the next frame will get. */
    u64 frame_index { 0 };

    /** Upper limit for a frame's `dt`, in nanoseconds. Set from `EngineConfig::max_dt`. */
    std::chrono::nanoseconds max_dt { 0 };

    /** The main window. Created by `init()` and destroyed by `cleanup()`. */
    SDL_Window *_window { nullptr };

    /** Directory containing the executable, from `SDL_GetBasePath`. Runtime files such as the
     * shaders and imgui.ini are resolved relative to it. */
    std::filesystem::path _base_dir;

    /** Owns the GPU context and draws `render_scene`. */
    VulkanRenderer renderer;

    /** The loaded glTF files. Replaced by `load_scene()`. */
    Scene current_scene;

    /** The GPU-side layout of `current_scene`, rebuilt by `load_scene()`. */
    RenderScene render_scene;

    /** The loaded models, indexed by `ModelHandle::index`. Destroyed models leave a null entry. */
    std::vector<std::unique_ptr<LoadedGLTF>> _models;
    /**
     * The model instances, indexed by `InstanceHandle::index`. Destroyed instances leave an entry
     * with a null `Instance::model`.
     */
    std::vector<Instance> _instances;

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
     * Applies a pending renderer resize and advances the clock and the frame index. While the
     * window is minimized, sleeps briefly instead, so the main loop doesn't spin.
     *
     * @return The new frame context, or `std::nullopt` if there is no new frame (e.g. the window is
     *         minimized).
     */
    [[nodiscard]] std::optional<FrameContext> begin_frame();

    /**
     * @brief Starts a new ImGui frame. Call once per frame, before any ImGui code.
     */
    void begin_ui();

    /**
     * @brief Renders and presents the current frame, then updates `stats.frametime`.
     *
     * Must come after `begin_ui()`, even if the frame has no UI, because it always finalizes and
     * draws the ImGui frame. Requests a renderer resize for the next `begin_frame()` if the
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

    ModelHandle load_model(const std::filesystem::path &gltf_path);

    InstanceHandle create_instance(
        const ModelHandle model, const glm::mat4 &transform = glm::mat4(1.0f));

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

    /**
     * @brief Reports whether `model` refers to a loaded model.
     *
     * @param model Any handle, including a null one.
     * @return False if the handle is null, out of range or its model was destroyed.
     */
    [[nodiscard]] bool is_alive(const ModelHandle model) const;

    /**
     * @brief Reports whether `instance` refers to an existing instance.
     *
     * Doesn't check whether the instance's model is still alive.
     *
     * @param instance Any handle, including a null one.
     * @return False if the handle is null, out of range or its instance was destroyed.
     */
    [[nodiscard]] bool is_alive(const InstanceHandle instance) const;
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
