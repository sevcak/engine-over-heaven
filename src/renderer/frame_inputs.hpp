#pragma once

#include "core/types.hpp"
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

/**
 * Per-frame camera and lighting state. Game code fills it each frame and passes it to the
 * renderer, which turns it into its scene uniform. Depends only on GLM and core types, so it can be
 * included without pulling in any graphics API headers.
 */
struct FrameInputs
{
    /** World-to-view transform. */
    glm::mat4 view { 1.0f };
    /**
     * View-to-clip transform. Use `perspective_reverse_z()` from `renderer/projection.hpp` unless
     * the game needs its own. A custom matrix must be reverse-Z (near maps to depth 1, far to 0)
     * and flip Y for Vulkan.
     */
    glm::mat4 proj { 1.0f };
    /** Camera position in world space. Also used to sort transparent surfaces. */
    glm::vec3 camera_position { 0.0f };
    /** Ambient light color. */
    glm::vec3 ambient_color { 0.1f, 0.1f, 0.1f };
    /** Sunlight color. */
    glm::vec3 sun_color { 1.0f, 1.0f, 1.0f };
    /** Sunlight direction. */
    glm::vec3 sun_direction { 0.0f, 1.0f, 0.5f };
    /** Sunlight intensity, multiplied with `sun_color` in the shader. */
    f32 sun_intensity { 1.0f };
};
