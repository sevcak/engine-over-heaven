#pragma once

#include <core/types.hpp>
#include <deque>
#include <span>
#include <vector>
#include <vk_types.hpp>

struct DescriptorLayoutBuilder
{
    std::vector<VkDescriptorSetLayoutBinding> bindings;

    void add_binding(u32 binding, VkDescriptorType type);

    void clear();

    /**
     * @brief Create a descriptor set layout from the added bindings.
     *
     * @param device Device to create the layout on.
     * @param shader_stages Shader stages that can access the bindings. Applied to every binding.
     * @param p_next Optional `pNext` chain for the layout's create info.
     * @param flags Layout creation flags.
     * @return The new layout. The caller destroys it.
     */
    VkDescriptorSetLayout build(VkDevice device, VkShaderStageFlags shader_stages,
        void *p_next = nullptr, VkDescriptorSetLayoutCreateFlags flags = 0);
};


struct DescriptorAllocatorGrowable
{
public:
    struct PoolSizeRatio
    {
        VkDescriptorType type{};
        f32 ratio = 0.0f;
    };

    void init(VkDevice device, u32 initial_sets, std::span<PoolSizeRatio> pool_ratios);

    void clear_pools(VkDevice device);

    void destroy_pools(VkDevice device);

    VkDescriptorSet try_allocate(
        VkDevice device, VkDescriptorSetLayout layout, void *p_next = nullptr);

    /**
     * @brief Allocate a descriptor set, moving on to another pool if the current one is full.
     * Aborts if the allocation fails.
     *
     * @param device Device the pools were created on.
     * @param layout Layout of the set.
     * @param p_next Optional `pNext` chain for the allocate info.
     * @return The new set, valid until `clear_pools` or `destroy_pools`. Never `VK_NULL_HANDLE`.
     */
    VkDescriptorSet allocate(VkDevice device, VkDescriptorSetLayout layout, void *p_next = nullptr);

private:
    std::vector<PoolSizeRatio> ratios;
    std::vector<VkDescriptorPool> full_pools;
    std::vector<VkDescriptorPool> ready_pools;
    u32 sets_per_pool = 0;

    VkDescriptorPool get_pool(VkDevice device);

    /**
     * @brief Create a descriptor pool.
     *
     * @param device Device to create the pool on.
     * @param set_count Most sets the pool can hold.
     * @param pool_ratios Descriptors of each type to reserve per set.
     * @return The new pool.
     */
    VkDescriptorPool create_pool(
        VkDevice device, u32 set_count, std::span<PoolSizeRatio> pool_ratios);
};

struct DescriptorWriter
{
    std::deque<VkDescriptorImageInfo> image_infos;
    std::deque<VkDescriptorBufferInfo> buffer_infos;
    std::vector<VkWriteDescriptorSet> writes;

    void write_image(int binding, VkImageView image, VkSampler sampler, VkImageLayout layout,
        VkDescriptorType type);

    void write_buffer(
        int binding, VkBuffer buffer, usize size, usize offset, VkDescriptorType type);

    void clear();

    /**
     * @brief Apply every queued write to a descriptor set.
     *
     * The writes stay queued, so call `clear` before reusing the writer for different contents.
     *
     * @param device Device the set was allocated on.
     * @param set The set to update. The GPU must not be using it.
     */
    void update_set(VkDevice device, VkDescriptorSet set);
};