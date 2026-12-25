#pragma once

#include "core/types.hpp"

/**
 * How finished frames are handed to the display. Independent of the graphics API, so applications
 * can choose one without including Vulkan headers. If the device doesn't support the chosen mode,
 * the renderer falls back to `Vsync`, which is always available.
 */
enum class PresentMode : u8
{
    /** Frames queue up and are shown one per display refresh. No tearing, frame rate is capped. */
    Vsync,
    /** A new frame replaces the one waiting for the next refresh. No tearing, uncapped. */
    Mailbox,
    /** Frames are shown right away, without waiting for a refresh. May tear, uncapped. */
    Immediate,
};
