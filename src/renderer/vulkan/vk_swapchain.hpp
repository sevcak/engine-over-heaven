#pragma once

#include "vk_context.hpp"
#include <core/types.hpp>

#include <vector>

/**
 * The window's swapchain and everything sized by its image count: the images, their views and one
 * render-finished semaphore per image. Owned by `VulkanRenderer`, recreated when the window
 * resizes.
 */
struct Swapchain
{
    VkSwapchainKHR handle = VK_NULL_HANDLE;
    VkFormat image_format = VK_FORMAT_UNDEFINED;
    std::vector<VkImage> images;
    std::vector<VkImageView> image_views;
    VkExtent2D extent;

    VkPresentModeKHR requested_present_mode { VK_PRESENT_MODE_FIFO_KHR };
    VkPresentModeKHR present_mode { VK_PRESENT_MODE_FIFO_KHR };

    /**
     * One per swapchain image, indexed by the acquired image index. The frame's submit signals it
     * and the present waits on it.
     */
    std::vector<VkSemaphore> render_semaphores;

    /**
     * @brief Create the swapchain, its image views and one render semaphore per image.
     *
     * @param gpu The GPU context whose device and surface the swapchain is created for.
     * @param width The desired width in pixels. The surface may pick a different `extent`.
     * @param height The desired height in pixels.
     * @param desired_present_mode The desired present mode. The surface may pick a different one,
     *                             based on what it supports.
     */
    void init(const GpuContext &gpu, u32 width, u32 height, VkPresentModeKHR desired_present_mode);

    /** Destroy everything `init` created. The GPU must be done with the images and semaphores. */
    void destroy(const GpuContext &gpu);

    /**
     * @brief Wait for the device to go idle, then rebuild the swapchain at a new size, with the
     * present mode originally requested in `init`.
     *
     * @param gpu The GPU context the swapchain was created with.
     * @param width The desired new width in pixels.
     * @param height The desired new height in pixels.
     */
    void recreate(const GpuContext &gpu, u32 width, u32 height);
};
