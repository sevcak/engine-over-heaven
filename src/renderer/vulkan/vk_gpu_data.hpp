#pragma once

/**
 * @file
 * Structs whose memory layout the shaders also define. Keep them in sync with
 * `shaders/gpu_types.glsl`, `shaders/input_structures.glsl` and the buffers in `shaders/cull.comp`.
 */

#include <array>
#include <core/types.hpp>
#include <glm/glm.hpp>
#include <vulkan/vulkan.h>

struct GPUObjectData
{
    glm::mat4 world_matrix;
    /**
     * Bounding sphere.
     *     - `.xyz` - Local origin.
     *     - `.w`   - Radius of the sphere.
     */
    glm::vec4 sphere_bounds;
    VkDeviceAddress vertex_buffer = 0;
    u32 padding[2];
};

struct GPURenderStats
{
    u32 visible_triangles = 0;
};

struct GPUSceneData
{
    glm::mat4 view;
    glm::mat4 proj;
    glm::mat4 viewproj;
    glm::vec4 ambient_color;
    /**
     * `sunlight_direction`:
     *  - `.xyz`: Direction
     */
    glm::vec4 sunlight_direction;
    /**
     * `sunlight_color`:
     *  - `.xyz`: Color
     *  - `.w`:   Sun intensity
     */
    glm::vec4 sunlight_color;
    glm::vec4 camera_position;
};

struct CullPushConstants
{
    std::array<glm::vec4, 5> frustum_planes;
    u32 object_count = 0;
    u32 cull_enabled = 0;
    u32 first_transparent_index = 0;

    /**
     * @brief Extract frustum planes from the view-projection matrix and store them into
     * `.frustum_planes`.
     *
     * Frustum planes are stored in the following order:
     *     - `0`: Left plane
     *     - `1`: Right plane
     *     - `2`: Bottom plane
     *     - `3`: Top plane
     *     - `4`: Near plane
     *
     * There is no far plane, since the projection is infinite.
     *
     * @param vp View-projection matrix with an infinite reverse-Z projection.
     */
    void extract_frustum_planes(const glm::mat4 &vp);
};
