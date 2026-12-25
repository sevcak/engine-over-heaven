#include "scene.hpp"

#include <assets/gltf_loader.hpp>
#include <core/types.hpp>

#include <utility>

void Scene::load_data(const GpuContext &gpu, const DefaultResources &defaults,
    MaterialSystem &material_system, const SceneDefinition &definition)
{
    gltfs.clear();
    root_transforms.clear();
    for (usize i = 0; i < definition.gltf_paths.size(); i++) {
        if (auto loaded_gltf = load_gltf(gpu, defaults, material_system, definition.gltf_paths[i])) {
            gltfs.push_back(std::move(loaded_gltf));
            root_transforms.push_back(i < definition.root_transforms.size()
                    ? definition.root_transforms[i]
                    : glm::mat4(1.0f));
        }
    }
}

void Scene::collect_surfaces(SurfaceList &surfaces)
{
    for (usize i = 0; i < gltfs.size(); i++) {
        gltfs[i]->collect_surfaces(root_transforms[i], surfaces);
    }
}
