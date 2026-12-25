#pragma once

/**
 * @file
 * Builds projection matrices that follow the renderer's clip-space conventions, for game code to
 * put in `FrameInputs::proj`.
 */

#include <core/types.hpp>

#include <cmath>

#include <glm/mat4x4.hpp>

/**
 * @brief Builds an infinite reverse-Z perspective projection for Vulkan.
 *
 * Maps view-space depth `-near_plane` to 1 and infinity to 0, matching the renderer's depth clear
 * of 0 and `VK_COMPARE_OP_GREATER_OR_EQUAL` test. There is no far plane. Y is flipped for Vulkan's
 * downward clip-space Y. Expects a right-handed view space looking down -Z.
 *
 * @param fov_y Vertical field of view, in radians.
 * @param aspect Width divided by height of the drawable extent.
 * @param near_plane Distance to the near plane. Must be greater than 0.
 * @return The view-to-clip matrix.
 */
inline glm::mat4 perspective_reverse_z(f32 fov_y, f32 aspect, f32 near_plane)
{
    const f32 focal_length = 1.0f / std::tan(fov_y * 0.5f);

    // GLM is column-major: m[column][row].
    glm::mat4 m(0.0f);
    m[0][0] = focal_length / aspect;
    // Negative to flip Y for Vulkan.
    m[1][1] = -focal_length;
    // The limit of the reverse-Z matrix as far goes to infinity: z_clip = near_plane, w_clip =
    // -z_view, so depth = near_plane / -z_view.
    m[2][3] = -1.0f;
    m[3][2] = near_plane;
    return m;
}
