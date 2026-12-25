#pragma once

#include <array>
#include <concepts>
#include <core/types.hpp>
#include <logger/logger.hpp>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vk_descriptors.hpp>

#include <vulkan/vulkan.h>

struct GpuContext;

enum MaterialPass : u8
{
    Opaque = 0,
    Transparent,
    Shadow,
    MaxPasses
};

struct MaterialPipeline
{
    VkPipeline pipeline { VK_NULL_HANDLE };
    VkPipelineLayout layout { VK_NULL_HANDLE };
};

struct MaterialInstance
{
    MaterialPipeline *pipeline = nullptr;
    VkDescriptorSet material_set = VK_NULL_HANDLE;
    MaterialPass pass_type{};
};

/** Renderer state that material pipelines are built against. */
struct MaterialPipelineInputs
{
    VkFormat color_format = VK_FORMAT_UNDEFINED;
    VkFormat depth_format = VK_FORMAT_UNDEFINED;
    /** Layout of descriptor set 0, which holds the per-frame scene data. */
    VkDescriptorSetLayout scene_data_layout = VK_NULL_HANDLE;
};

class IMaterialType
{
public:
    virtual ~IMaterialType() = default;

    virtual void build_pipelines(const GpuContext &gpu, const MaterialPipelineInputs &inputs) = 0;

    virtual void clear_resources(VkDevice device) = 0;
};

class MaterialSystem
{
private:
    std::unordered_map<std::type_index, std::unique_ptr<IMaterialType>> registered_types;

public:
    /**
     * @brief Register a material type within the system. Aborts if it is already registered.
     *
     * @tparam T The type of the material to register. Must be derived from \c IMaterialType.
     */
    template <std::derived_from<IMaterialType> T>
    void register_type()
    {
        std::type_index type_id = typeid(T);
        auto [_, inserted] = registered_types.try_emplace(type_id, std::make_unique<T>());
        if (!inserted) {
            OH_LOG_FATAL("Material type already registered: {}.", type_id.name());
        }
    }

    /**
     * @brief Get a registered material type. Aborts if it isn't registered.
     *
     * @tparam T The type of the material to retrieve. Must be derived from \c IMaterialType.
     * @return The system's instance of the type, valid until `clear_resources`.
     */
    template <std::derived_from<IMaterialType> T>
    T &get_type()
    {
        std::type_index type_id = typeid(T);
        auto it = registered_types.find(type_id);
        if (it == registered_types.end()) {
            OH_LOG_FATAL("Material type not registered: {}.", type_id.name());
        }

        return *static_cast<T *>(it->second.get());
    }

    /**
     * Clear all resources associated with the material system.
     *
     * @param device The Vulkan device.
     */
    void clear_resources(VkDevice device);

    /**
     * Build all necessary Vulkan pipelines for the registered material types.
     *
     * @param gpu The GPU context used to create the pipelines.
     * @param inputs Attachment formats and the scene descriptor set layout to build against.
     */
    void build_pipelines(const GpuContext &gpu, const MaterialPipelineInputs &inputs);
};

class GLTFMetallic_Roughness : public IMaterialType
{
public:
    std::array<MaterialPipeline, static_cast<usize>(MaterialPass::MaxPasses)> pipelines;

    VkDescriptorSetLayout material_layout { VK_NULL_HANDLE };

    struct MaterialConstants
    {
        glm::vec4 color_factors;
        glm::vec4 metal_rough_factors;
        // Padding
        std::array<glm::vec4, 14> extra;
    };

    struct MaterialResources
    {
        AllocatedImage color_image;
        VkSampler color_sampler = VK_NULL_HANDLE;
        AllocatedImage metal_rough_image;
        VkSampler metal_rough_sampler = VK_NULL_HANDLE;
        VkBuffer data_buffer = VK_NULL_HANDLE;
        u32 data_buffer_offset = 0;
    };

    MaterialInstance write_material(VkDevice device, MaterialPass pass,
        const MaterialResources &resources, DescriptorAllocatorGrowable &descriptor_allocator);

    /**
     * @brief Create `material_layout` and the opaque and transparent pipelines.
     *
     * Both pipelines share one layout. The transparent one blends additively and doesn't write
     * depth. The `Shadow` slot of `pipelines` stays empty.
     *
     * @param gpu The GPU context used to create the pipelines and to find the shaders.
     * @param inputs Attachment formats and the scene descriptor set layout to build against.
     */
    void build_pipelines(const GpuContext &gpu, const MaterialPipelineInputs &inputs) override;

    void clear_resources(VkDevice device) override;
};

struct GLTFMaterial
{
    MaterialInstance data;
};