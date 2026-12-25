#pragma once
#include <filesystem>
#include <vector>
#include <vk_types.hpp>

namespace vkutil {
    /**
     * @brief Load a SPIR-V file and create a shader module from it.
     *
     * The engine cannot run without its shaders, so any failure (missing or unreadable file,
     * malformed SPIR-V, module creation error) logs a fatal message naming the file and aborts.
     *
     * @param file_path Path to the `.spv` file.
     * @param device Device to create the module on.
     * @return The created shader module. Never `VK_NULL_HANDLE`.
     */
    VkShaderModule load_shader_module(const std::filesystem::path &file_path, VkDevice device);
};

class PipelineBuilder {
public:
    std::vector<VkPipelineShaderStageCreateInfo> _shader_stages;

    VkPipelineInputAssemblyStateCreateInfo _input_assembly;
    VkPipelineRasterizationStateCreateInfo _rasterizer;
    VkPipelineColorBlendAttachmentState _color_blend_attachment;
    VkPipelineMultisampleStateCreateInfo _multisampling;
    VkPipelineLayout _pipeline_layout = VK_NULL_HANDLE;
    VkPipelineDepthStencilStateCreateInfo _depth_stencil;
    VkPipelineRenderingCreateInfo _render_info;
    VkFormat _color_attachment_format = VK_FORMAT_UNDEFINED;

    PipelineBuilder() { clear(); }

    void clear();

    /**
     * @brief Create a graphics pipeline from the current state.
     *
     * Set `_pipeline_layout` first. The pipeline uses dynamic rendering, dynamic viewport and
     * scissor, one color attachment and no vertex input. The builder is left unchanged, so it can
     * be tweaked and used again.
     *
     * @param device Device to create the pipeline on.
     * @return The new pipeline, or `VK_NULL_HANDLE` if creation failed, which is logged as an
     * error.
     */
    VkPipeline build_pipeline(VkDevice device);

    void set_shaders(VkShaderModule vertex_shader, VkShaderModule fragment_shader);

    void set_input_topology(VkPrimitiveTopology topology);

    void set_polygon_mode(VkPolygonMode mode);

    void set_cull_mode(VkCullModeFlags cull_mode, VkFrontFace front_face);

    void set_multisampling_none();

    /** Write the fragment color as is, replacing what is in the attachment. */
    void disable_blending();

    void set_color_attachment_format(VkFormat format);

    void set_depth_format(VkFormat format);

    void disable_depth_test();

    void enable_depth_test(bool depth_write_enable, VkCompareOp op);

    /** Add the fragment color, scaled by its alpha, to what is in the attachment. */
    void enable_blending_additive();

    /** Mix the fragment color with what is in the attachment, weighted by the fragment's alpha. */
    void enable_blending_alphablend();
};