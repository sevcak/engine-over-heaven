#pragma once

#include <core/types.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Camera
{
public:
    glm::vec3 velocity { 0.0f };
    glm::vec3 position { 0.0f };
    f32 pitch { 0.0f };
    f32 yaw { 0.0f };

    /**
     * @brief Computes the world-to-view transform from `position`, `pitch` and `yaw`.
     *
     * @return The view matrix, for a right-handed view space looking down -Z.
     */
    glm::mat4 get_view_matrix() const;

    /**
     * @brief Computes the camera's orientation: pitch around X, then yaw around -Y.
     *
     * Positive pitch looks up and positive yaw turns right.
     *
     * @return The view-to-world rotation, without translation.
     */
    glm::mat4 get_rotation_matrix() const;

    /**
     * @brief Computes the direction the camera looks in.
     *
     * @return The camera's -Z axis in world space, unit length.
     */
    glm::vec3 get_forward_vector() const;

    /**
     * @brief Computes the direction to the camera's right.
     *
     * @return The camera's +X axis in world space, unit length.
     */
    glm::vec3 get_right_vector() const;

    /**
     * @brief Computes the camera's up direction, which tilts with `pitch`.
     *
     * @return The camera's +Y axis in world space, unit length.
     */
    glm::vec3 get_up_vector() const;
};

/**
 * @brief Build an infinite reverse-Z perspective projection for Vulkan.
 *
 * Maps view-space depth `-near` to 1 and infinity to 0, so clear depth to 0 and test with
 * `VK_COMPARE_OP_GREATER_OR_EQUAL`. There is no far plane. Y is flipped for Vulkan's
 * downward clip-space Y. Expects a right-handed view space looking down -Z.
 *
 * @param fov_y Vertical field of view, in radians.
 * @param aspect Width divided by height of the drawable extent.
 * @param near Distance to the near plane. Must be greater than 0.
 * @return The view-to-clip matrix.
 */
glm::mat4 perspective_reverse_z(f32 fov_y, f32 aspect, f32 near);
