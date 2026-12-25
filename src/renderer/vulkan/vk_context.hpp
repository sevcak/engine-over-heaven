#pragma once

#include "core/types.hpp"
#include "vk_types.hpp"
#include <filesystem>
#include <functional>
#include <span>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

struct SDL_Window;

/**
 * The Vulkan device and everything needed to create GPU resources with it: instance, device,
 * queue, VMA allocator and a command buffer for blocking uploads. Owned by `VulkanRenderer`.
 */
struct GpuContext
{
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debug_messenger = VK_NULL_HANDLE;
    VkPhysicalDevice physical_device = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkQueue graphics_queue = VK_NULL_HANDLE;
    u32 graphics_queue_family = 0;
    VmaAllocator allocator = VK_NULL_HANDLE;

    /** Command pool, buffer and fence used by `immediate_submit`. */
    VkCommandPool imm_cmd_pool = VK_NULL_HANDLE;
    VkCommandBuffer imm_cmd_buffer = VK_NULL_HANDLE;
    VkFence imm_fence = VK_NULL_HANDLE;

    /** Directory holding the compiled `.spv` shaders. */
    std::filesystem::path shader_dir;

    /**
     * @brief Create the instance, surface, device, queue, allocator and immediate-submit objects.
     *
     * @param shader_directory Directory holding the compiled `.spv` shaders, stored in
     * `shader_dir`.
     */
    void init(SDL_Window *window, std::filesystem::path shader_directory);

    /** Destroy everything `init` created. Every resource created through this context must be
     * destroyed first. */
    void destroy();

    /**
     * @brief Record commands into the immediate command buffer, submit them and wait until the GPU
     * has finished executing them.
     *
     * Blocking, so only use it at load time, never per frame.
     */
    void immediate_submit(std::function<void(VkCommandBuffer cmd)> &&function) const;

    /**
     * @brief Create a persistently mapped buffer.
     *
     * @param alloc_size Size of the buffer in bytes.
     */
    AllocatedBuffer create_buffer(
        usize alloc_size, VkBufferUsageFlags usage, VmaMemoryUsage memory_usage) const;

    void destroy_buffer(const AllocatedBuffer &buffer) const;

    /**
     * @brief Create an uninitialized device-local image and its view.
     *
     * @param format Pixel format. `VK_FORMAT_D32_SFLOAT` creates a depth view.
     * @param mipmapped Allocate a full mip chain.
     */
    AllocatedImage create_image(
        VkExtent3D size, VkFormat format, VkImageUsageFlags usage, bool mipmapped = false) const;

    /**
     * @brief Create a device-local image, upload RGBA8 pixel data into it and transition it for
     * shader reads. Blocks until the upload is done.
     *
     * @param data Tightly packed pixels, 4 bytes per pixel.
     * @param usage Vulkan image usage flags. Transfer usage is added automatically.
     * @param mipmapped Allocate and generate a full mip chain.
     */
    AllocatedImage create_image(const void *data, VkExtent3D size, VkFormat format,
        VkImageUsageFlags usage, bool mipmapped = false) const;

    void destroy_image(const AllocatedImage &image) const;

    /**
     * @brief Upload a mesh into device-local vertex and index buffers. Blocks until the upload is
     * done.
     *
     * @param vertices Vertex data, read by the shaders through the buffer device address.
     * @return The new buffers and the vertex buffer's device address.
     */
    GPUMeshBuffers upload_mesh(std::span<u32> indices, std::span<Vertex> vertices) const;

    /**
     * @brief Copy data into a new device-local buffer through a staging buffer. Blocks until the
     * upload is done.
     *
     * @param size Size of the data in bytes.
     * @param usage Vulkan buffer usage flags. Transfer usage is added automatically.
     */
    AllocatedBuffer upload_to_device_local(
        const void *data, usize size, VkBufferUsageFlags usage) const;
};
