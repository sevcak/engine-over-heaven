#pragma once

/**
 * @file
 * The Vulkan renderer: owns the GPU context, swapchain, passes and per-frame resources, and records
 * one frame per `draw()` call. Also defines the per-frame result and stats `draw()`
 * returns.
 */

#include "vk_context.hpp"
#include "vk_default_resources.hpp"
#include "vk_descriptors.hpp"
#include "vk_frame.hpp"
#include "vk_gpu_data.hpp"
#include "vk_imgui.hpp"
#include "vk_material_system.hpp"
#include "vk_render_scene.hpp"
#include "vk_swapchain.hpp"
#include "vk_types.hpp"

#include "passes/background_pass.hpp"
#include "passes/cull_pass.hpp"
#include "passes/forward_pass.hpp"

#include <core/types.hpp>
#include <renderer/frame_inputs.hpp>
#include <renderer/present_mode.hpp>
#include <vector>
#include <vulkan/vulkan_core.h>

struct SDL_Window;

struct RenderStats
{
    int visible_triangle_count { 0 };
    int total_triangle_count { 0 };
    int drawcall_count { 0 };
    /** Time spent drawing the mesh, in milliseconds. */
    f32 mesh_draw_time { 0.0f };

    void reset_counters();
};

enum class [[nodiscard]] FrameResult : u8
{
    /** The frame was presented and the swapchain is still usable as-is. */
    Ok,
    /** Acquire or present reported the swapchain as out of date or suboptimal. Resize it. */
    SwapchainNeedsRebuild,
};

class VulkanRenderer
{
public:
    bool _is_initialized { false };

    int _frame_number { 0 };

    struct SDL_Window *_window { nullptr };

    GpuContext _gpu;

    Swapchain _swapchain;

    FrameData _frames[FRAME_OVERLAP];

    FrameData &get_current_frame() { return _frames[_frame_number % FRAME_OVERLAP]; }

    AllocatedImage _draw_image;
    AllocatedImage _depth_image;

    VkExtent2D _draw_extent;

    DescriptorAllocatorGrowable _global_descriptor_allocator;

    VkDescriptorSetLayout _gpu_scene_data_descriptor_layout;

    BackgroundPass _background;
    CullPass _cull;

    /** The debug UI backend's descriptor pool, from `init_imgui`. */
    VkDescriptorPool _imgui_pool { VK_NULL_HANDLE };

    MaterialSystem _material_system;
    DefaultResources _default_resources;

    /**
     * @brief Create the GPU context, swapchain, render targets, passes and debug UI backend.
     *
     * @param window Window to render into.
     * @param width Drawable width of the window in pixels.
     * @param height Drawable height of the window in pixels.
     * @param shader_dir Directory holding the compiled `.spv` shaders.
     * @param imgui_ini_path File the debug UI saves its window layout to.
     * @param present_mode The desired swapchain present mode. Falls back to another one if the
     *                     surface doesn't support it.
     */
    void init(SDL_Window *window, u32 width, u32 height, std::filesystem::path shader_dir,
        const std::filesystem::path &imgui_ini_path, PresentMode present_mode);

    void cleanup();

    /**
     * @brief Render the scene into the offscreen draw image, then blit it to the swapchain.
     *
     * @param scene The scene to render.
     * @param frame_inputs Per-frame inputs such as camera matrices and lighting.
     * @param stats Output parameter for per-frame statistics.
     * @return `FrameResult::SwapchainNeedsRebuild` if acquire or present reported the swapchain
     *         as out of date or suboptimal, otherwise `FrameResult::Ok`.
     */
    FrameResult draw(RenderScene &scene, const FrameInputs &frame_inputs, RenderStats &stats);

    /**
     * @brief Rebuild the swapchain and the render targets at a new size.
     *
     * Waits for the GPU to go idle first. Also points the background pass at the new draw image.
     *
     * @param width The new drawable width of the window in pixels.
     * @param height The new drawable height of the window in pixels.
     */
    void resize(u32 width, u32 height);

private:
    /**
     * @brief Create the offscreen draw image and depth image that the scene renders into.
     *
     * Called at startup and again by `resize()`, which destroys the old ones first. `draw()` may
     * render into only a part of them, depending on `r.render_scale`.
     *
     * @param extent The size of both images in pixels.
     */
    void create_render_targets(VkExtent2D extent);

    /** Destroy the draw and depth images. The GPU must be idle. */
    void destroy_render_targets();

    /** Create each frame's command pool and its main command buffer. */
    void init_commands();
    /** Destroy each frame's command pool, which frees its command buffer. The GPU must be idle. */
    void destroy_commands();

    /** Create each frame's render fence (signaled) and swapchain-acquire semaphore. */
    void init_sync_structures();
    /** Destroy each frame's render fence and swapchain-acquire semaphore. The GPU must be idle. */
    void destroy_sync_structures();

    /** Create the global and per-frame descriptor allocators and the scene-data set layout. */
    void init_descriptors();
    /**
     * Destroy the scene-data set layout and every descriptor pool. Everything with sets from the
     * global allocator must already be destroyed.
     */
    void destroy_descriptors();

    /** Register the material types and build their pipelines. */
    void init_pipelines();
    /** Destroy the material pipelines and layouts. The GPU must be idle. */
    void destroy_pipelines();

    /** Create each frame's indirect, render-stats and transparent-order buffers. */
    void init_object_buffers();
    /** Destroy each frame's indirect, render-stats and transparent-order buffers. */
    void destroy_object_buffers();

    /**
     * @brief Upload `gpu_scene_data` into the current frame's uniform buffer and build the set that
     * every material pipeline binds as set 0.
     *
     * @param scene The scene whose object buffer goes into binding 1.
     * @param gpu_scene_data The scene data to upload into the uniform buffer.
     * @return The set, allocated from the current frame's descriptor allocator.
     */
    VkDescriptorSet create_scene_data_set(
        const RenderScene &scene, const GPUSceneData &gpu_scene_data);
};
