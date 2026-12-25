#include "engine.hpp"

#include <SDL.h>
#include <SDL_vulkan.h>

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstring>
#include <optional>
#include <ratio>
#include <string>
#include <thread>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_vulkan.h"
#include "logger/logger.hpp"
#include <core/types.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>
#include <scene/scene.hpp>

void Engine::start_clock()
{
    previous_frame_start = std::chrono::steady_clock::now();
}

void Engine::init(const EngineConfig &config)
{
    SDL_Init(SDL_INIT_VIDEO);

    char *base_path_ptr = SDL_GetBasePath();
    if (base_path_ptr) {
        // SDL2 returns UTF-8, so use `u8string` to build the std::filesystem::path properly.
        // This is necessary because Windows allows UTF-8 non-ascii paths.
        std::u8string base_path_utf8(base_path_ptr, base_path_ptr + std::strlen(base_path_ptr));
        _base_dir = std::filesystem::path(base_path_utf8).lexically_normal();
        SDL_free(base_path_ptr);
    } else {
        OH_LOG_FATAL("SDL_GetBasePath failed: {}", SDL_GetError());
    }

    Uint32 window_flags = SDL_WINDOW_VULKAN | (config.resizable ? SDL_WINDOW_RESIZABLE : 0)
        | (config.start_fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);

    _window = SDL_CreateWindow(config.title.c_str(), SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED, config.width, config.height, window_flags);

    int w, h;
    SDL_Vulkan_GetDrawableSize(_window, &w, &h);
    renderer.init(
        _window, w, h, _base_dir / "shaders", _base_dir / "imgui.ini", config.present_mode);

    max_dt = config.max_dt;

    _is_initialized = true;
}

void Engine::cleanup()
{
    if (_is_initialized) {
        vkDeviceWaitIdle(renderer._gpu.device);

        // The scene's buffers and the glTFs free their GPU resources, so they must go before the
        // renderer.
        destroy_render_scene(renderer._gpu, render_scene);
        current_scene.gltfs.clear();

        renderer.cleanup();

        SDL_DestroyWindow(_window);
    }
}

std::optional<SDL_Event> Engine::poll_event()
{
    SDL_Event e;
    if (SDL_PollEvent(&e) == 0) {
        return std::nullopt;
    }

    if (e.type == SDL_QUIT) {
        quit_requested = true;
    }

    if (e.type == SDL_WINDOWEVENT) {
        if (e.window.event == SDL_WINDOWEVENT_MINIMIZED) {
            _stop_rendering = true;
        }
        if (e.window.event == SDL_WINDOWEVENT_RESTORED) {
            _stop_rendering = false;
        }
        if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
            _resize_requested = true;
        }
    }

    ImGui_ImplSDL2_ProcessEvent(&e);

    return e;
}

std::optional<FrameContext> Engine::begin_frame()
{
    if (_stop_rendering) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return std::nullopt;
    }

    if (_resize_requested) {
        int w, h;
        SDL_Vulkan_GetDrawableSize(_window, &w, &h);
        renderer.resize(w, h);
        _resize_requested = false;
    }

    auto now = std::chrono::steady_clock::now();
    std::chrono::nanoseconds dt =
        std::min(duration_cast<std::chrono::nanoseconds>(now - previous_frame_start), max_dt);
    previous_frame_start = now;
    elapsed += dt;

    FrameContext frame_ctx = {
        .dt = dt,
        .dt_seconds = std::chrono::duration<f32>(dt).count(),
        .elapsed = elapsed,
        .frame_index = frame_index,
        .drawable_width = renderer._swapchain.extent.width,
        .drawable_height = renderer._swapchain.extent.height,
    };

    frame_index++;

    return frame_ctx;
}

void Engine::begin_ui()
{
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void Engine::end_frame(const FrameInputs &frame_inputs)
{
    ImGui::Render();

    const FrameResult result = renderer.draw(render_scene, frame_inputs, stats.render);
    if (result == FrameResult::SwapchainNeedsRebuild) {
        _resize_requested = true;
    }

    const auto frame_end = std::chrono::steady_clock::now();
    stats.frametime =
        std::chrono::duration<f32, std::milli>(frame_end - previous_frame_start).count();
}

void Engine::load_scene(const SceneDefinition &scene)
{
    // The GPU may still be using the old scene's buffers and textures.
    vkDeviceWaitIdle(renderer._gpu.device);

    destroy_render_scene(renderer._gpu, render_scene);
    current_scene.gltfs.clear();

    current_scene.load_data(
        renderer._gpu, renderer._default_resources, renderer._material_system, scene);

    DrawContext surfaces;
    current_scene.collect_surfaces(surfaces);
    render_scene = build_render_scene(renderer._gpu, surfaces);
}

bool Engine::ui_captures_mouse() const
{
    return ImGui::GetIO().WantCaptureMouse;
}

bool Engine::ui_captures_keyboard() const
{
    return ImGui::GetIO().WantCaptureKeyboard;
}

void Engine::wait_idle()
{
    vkDeviceWaitIdle(renderer._gpu.device);
}

void Engine::request_quit()
{
    quit_requested = true;
}