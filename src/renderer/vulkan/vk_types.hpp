#pragma once

#include <vk_mem_alloc.h>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan.h>

#include <core/types.hpp>

#include <logger/logger.hpp>

#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

#define VK_CHECK(x)                                                                                \
    do {                                                                                           \
        const VkResult err = x;                                                                    \
        if (err) {                                                                                 \
            OH_LOG_FATAL("Detected Vulkan error: {}", string_VkResult(err));                       \
        }                                                                                          \
    } while (0)

struct AllocatedImage
{
    VkImage image = VK_NULL_HANDLE;
    VkImageView image_view = VK_NULL_HANDLE;
    VmaAllocation allocation = VK_NULL_HANDLE;
    VkExtent3D image_extent;
    VkFormat image_format = VK_FORMAT_UNDEFINED;
};

struct AllocatedBuffer
{
    VkBuffer buffer = VK_NULL_HANDLE;
    VmaAllocation allocation = nullptr;
    VmaAllocationInfo info {};
};

struct Bounds
{
    glm::vec3 origin;
    f32 sphere_radius = 0.0f;
    glm::vec3 extents;
};

struct Vertex
{
    glm::vec3 position;
    f32 uv_x = 0.0f;
    glm::vec3 normal;
    f32 uv_y = 0.0f;
    glm::vec4 color;
};

/**
 * Structure holding the resources needed for a mesh.
 */
struct GPUMeshBuffers
{
    AllocatedBuffer index_buffer;
    AllocatedBuffer vertex_buffer;
    VkDeviceAddress vertex_buffer_address = 0;
};

struct DrawContext;

class IRenderable
{
    virtual void draw(const glm::mat4 &top_matrix, DrawContext &ctx) = 0;

public:
    virtual ~IRenderable() = default;
};
