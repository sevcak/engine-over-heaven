#pragma once

#include <vulkan/vulkan.h>

namespace vkutil {
    /**
     * @brief Record a layout transition of every mip level and array layer of an image.
     *
     * The barrier makes all earlier commands finish before any later ones start, so it is always
     * safe but not cheap. The depth aspect is used only if `new_layout` is
     * `DEPTH_ATTACHMENT_OPTIMAL`, otherwise the image is treated as a color image.
     *
     * @param cmd The command buffer to record into.
     * @param image The image to transition.
     * @param current_layout The layout the image is in. `UNDEFINED` discards its contents.
     * @param new_layout The layout to transition the image to.
     */
    void transition_image(VkCommandBuffer cmd,
        VkImage image,
        VkImageLayout current_layout,
        VkImageLayout new_layout
    );

    void copy_image_to_image(VkCommandBuffer cmd,
        VkImage src, VkImage dst,
        VkExtent2D src_size, VkExtent2D dst_size
    );

    void generate_mipmaps(VkCommandBuffer cmd, VkImage image, VkExtent2D image_size);
}