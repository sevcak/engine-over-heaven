#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

/**
 * Per-frame camera and lighting state. Game code fills it each frame and passes it to the
 * renderer, which turns it into its scene uniform. Depends only on GLM, so it can be included
 * without pulling in any graphics API headers.
 */
struct FrameInputs
{
    /** World-to-view transform. */
    glm::mat4 view;
    /** View-to-clip transform (reverse-Z, Y flipped for Vulkan). */
    glm::mat4 proj;
    /** Camera position in world space, `.w` = 1. Also used to sort transparent surfaces. */
    glm::vec4 camera_position;
    /** Ambient light color. */
    glm::vec4 ambient_color;
    /** Sunlight color. */
    glm::vec4 sun_color;
    /** `.xyz`: sunlight direction, `.w`: sun power. */
    glm::vec4 sun_direction;
};
