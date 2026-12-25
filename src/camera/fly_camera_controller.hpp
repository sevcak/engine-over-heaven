#pragma once

#include <SDL_events.h>
#include <camera/camera.hpp>
#include <core/types.hpp>

class FlyCameraController {
public:
    Camera *camera { nullptr };

    f32 move_speed { 15.0f };
    f32 sprint_multiplier { 2.5f };
    f32 mouse_sensitivity { 0.0025f };

    bool is_captured { false };

    explicit FlyCameraController(Camera *cam = nullptr);

    /**
     * @brief Updates mouse capture and turns the camera from an SDL event.
     *
     * Holding the right mouse button captures the mouse, unless the UI is using it. F1 and Tab
     * toggle the capture and Escape releases it. While captured, mouse motion changes the camera's
     * yaw and pitch, with pitch clamped to 89 degrees either way.
     *
     * @param e The event to process. Irrelevant events are ignored.
     */
    void process_sdl_event(const SDL_Event &e);

    /**
     * @brief Moves the camera from the current keyboard state.
     *
     * WASD moves along the view direction, E/Space and Q/Left Ctrl move along the world up axis,
     * and Left Shift sprints. Does nothing unless the mouse is captured and a camera is attached.
     *
     * @param dt Time since the last update, in seconds.
     */
    void update(f32 dt);

    void set_captured(bool captured);
    void toggle_captured();
};
