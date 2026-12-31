#include "demo_app.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <ratio>

#include "imgui.h"
#include <glm/gtc/type_ptr.hpp>

#include <core/cvars.hpp>
#include <core/types.hpp>
#include <engine/engine.hpp>
#include <renderer/frame_context.hpp>
#include <renderer/frame_inputs.hpp>
#include <renderer/projection.hpp>

static AutoCVar_Float cvar_main_fov(
    "r.main_fov", "FOV for the main camera", 70.0f, CVarFlags::EditFloatDrag);

void DemoApp::init(Engine &engine)
{
    // The define is an ordinary string literal, so `path` would guess its encoding. Prefixing it
    // with an empty u8 literal makes the whole literal char8_t, which `path` reads as UTF-8.
    std::filesystem::path assets_path { u8"" ASSETS_PATH };

    scene_definitions.push_back({
        .name = "Structure",
        .entries = { { assets_path / "structure.glb" } },
    });
    scene_definitions.push_back({
        .name = "Sponza",
        .entries = {
            { assets_path / "sponza" / "main_sponza" / "NewSponza_Main_glTF_003.gltf" },
            { assets_path / "sponza" / "pkg_a_curtains" / "NewSponza_Curtains_glTF.gltf" },
        },
    });

    main_camera.position = glm::vec3(0.0f, 3.0f, 0.0f);
    camera_controller.camera = &main_camera;

    current_scene_index = 0;
    engine.load_scene(scene_definitions[current_scene_index]);
}

void DemoApp::event(Engine &, const SDL_Event &event)
{
    camera_controller.process_sdl_event(event);
}

FrameInputs DemoApp::update(Engine &engine, const FrameContext &frame_ctx)
{
    if (requested_scene_index != -1 && requested_scene_index != current_scene_index) {
        engine.load_scene(scene_definitions[requested_scene_index]);
        current_scene_index = requested_scene_index;
    }
    requested_scene_index = -1;

    const auto start_time = std::chrono::steady_clock::now();

    camera_controller.update(frame_ctx.dt_seconds);

    const glm::mat4 view = main_camera.get_view_matrix();
    const f32 fov_deg = std::clamp(static_cast<f32>(cvar_main_fov.get()), 10.0f, 170.0f);
    const glm::mat4 projection = perspective_reverse_z(glm::radians(fov_deg),
        static_cast<f32>(frame_ctx.drawable_width) / static_cast<f32>(frame_ctx.drawable_height),
        0.1f);

    const auto end_time = std::chrono::steady_clock::now();
    stats.scene_update_time = std::chrono::duration<f32, std::milli>(end_time - start_time).count();

    return {
        .view = view,
        .proj = projection,
        .camera_position = main_camera.position,
        .ambient_color = glm::vec3(0.1f),
        .sun_color = glm::vec3(1.0f),
        .sun_direction = glm::vec3(0.0f, 1.0f, 0.5f),
    };
}

void DemoApp::ui(Engine &engine)
{
    if (ImGui::Begin("Stats")) {
        ImGui::Text("Frametime: %f", engine.stats.frametime);
        ImGui::Text("Scene Update Time: %f", stats.scene_update_time);
        ImGui::Text("Mesh Draw Time: %f", engine.stats.render.mesh_draw_time);
        ImGui::Text("Total Triangles %i", engine.stats.render.total_triangle_count);
        ImGui::Text("Visible Triangles %i", engine.stats.render.visible_triangle_count);
        ImGui::Text("Draw calls %i", engine.stats.render.drawcall_count);
    }
    ImGui::End();

    if (ImGui::Begin("Background")) {
        BackgroundPass &background = engine.renderer._background;
        ComputeEffect &selected = background.effects[background.current_effect_index];

        ImGui::Text("Selected effect: %s", selected.name);

        ImGui::SliderInt("Effect Index", &background.current_effect_index, 0,
            static_cast<int>(background.effects.size()) - 1);

        ImGui::InputFloat4("data1", glm::value_ptr(selected.data.data1));
        ImGui::InputFloat4("data2", glm::value_ptr(selected.data.data2));
        ImGui::InputFloat4("data3", glm::value_ptr(selected.data.data3));
        ImGui::InputFloat4("data4", glm::value_ptr(selected.data.data4));
    }
    ImGui::End();

    if (ImGui::Begin("Scene")) {
        const char *preview =
            current_scene_index >= 0 ? scene_definitions[current_scene_index].name.c_str() : "";
        if (ImGui::BeginCombo("Scene", preview)) {
            for (int i = 0; i < static_cast<int>(scene_definitions.size()); i++) {
                const bool is_selected = (i == current_scene_index);
                if (ImGui::Selectable(scene_definitions[i].name.c_str(), is_selected)) {
                    requested_scene_index = i;
                }
                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }
    ImGui::End();

    CVarSystem::get()->draw_imgui_editor();
}

void DemoApp::shutdown(Engine &) {}