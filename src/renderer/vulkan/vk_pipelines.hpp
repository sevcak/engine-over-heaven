#pragma once
#include <filesystem>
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
    VkPipelineLayout _pipeline_layout;
    VkPipelineDepthStencilStateCreateInfo _depth_stencil;
    VkPipelineRenderingCreateInfo _render_info;
    VkFormat _color_attachment_format;

    PipelineBuilder() { clear(); }

    void clear();

    VkPipeline build_pipeline(VkDevice device);

    void set_shaders(VkShaderModule vertex_shader, VkShaderModule fragment_shader);

    void set_input_topology(VkPrimitiveTopology topology);

    void set_polygon_mode(VkPolygonMode mode);

    void set_cull_mode(VkCullModeFlags cull_mode, VkFrontFace front_face);

    void set_multisampling_none();

    void disable_blending();

    void set_color_attachment_format(VkFormat format);

    void set_depth_format(VkFormat format);

    void disable_depth_test();

    void enable_depth_test(bool depth_write_enable, VkCompareOp op);

    void enable_blending_additive();

    void enable_blending_alphablend();
};