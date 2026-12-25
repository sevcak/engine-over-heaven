#pragma once

#include <core/types.hpp>

#include <chrono>

/**
 * A struct containing the context for a single frame of rendering.
 *
 * It is filled by the engine and passed to the application.
 */
struct FrameContext
{
    /** Time since the previous frame started, clamped to `max_dt`. */
    std::chrono::nanoseconds dt;
    /** `dt` converted to seconds once per frame. */
    f32 dt_seconds;
    /** Application time: the sum of the clamped `dt` values. A hitch never fast-forwards it. */
    std::chrono::nanoseconds elapsed;
    /** The index of the current frame: the number of frames since start. */
    u64 frame_index;
    /** The width of the drawable extent. */
    u32 drawable_width;
    /** The height of the drawable extent. */
    u32 drawable_height;
};