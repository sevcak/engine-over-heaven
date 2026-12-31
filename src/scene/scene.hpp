#pragma once

/**
 * @file
 * Scenes as the engine sees them: which glTF files make up a scene, and the loaded result.
 * Independent of the renderer's GPU layout, which is built from `Scene::collect_surfaces`.
 */

#include <filesystem>
#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "handles.hpp"
#include "vk_render_scene.hpp"

struct DefaultResources;
struct GpuContext;
class MaterialSystem;

/**
 * @brief A single glTF file and the transform applied to its root nodes when building a scene.
 */
struct SceneDefinitionEntry
{
    /** Path to a glTF or GLB file. */
    std::filesystem::path gltf_path;
    /** Transform applied to the glTF's root nodes. */
    glm::mat4 root_transform { 1.0f };
};

/**
 * What a scene is made of. Plain data with no GPU resources, so it is cheap to copy and to keep a
 * list of.
 */
struct SceneDefinition
{
    std::string name;
    std::vector<SceneDefinitionEntry> entries;
};

/**
 * A loaded `SceneDefinition`. Owns the glTFs (and through them the meshes, textures and materials)
 * that a `RenderScene` points into, so it must outlive the `RenderScene` built from it.
 */
struct Scene
{
    std::vector<InstanceHandle> instances;
};
