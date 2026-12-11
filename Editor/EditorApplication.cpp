#include "EditorApplication.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <utility>

#include <imgui.h>
#include <nlohmann/json.hpp>
#include <rlImGui.h>
#include <raymath.h>
#include <rlgl.h>

namespace fs = std::filesystem;
using nlohmann::json;

namespace pace::editor {
namespace {
Color objectColor(int index) {
    return index == 0 ? Color{224, 126, 66, 255} : Color{94, 153, 208, 255};
}
}

int EditorApplication::run() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "PACE Engine 0.1.0");
    SetTargetFPS(60);
    viewport_ = LoadRenderTexture(1100, 650);
    camera_.position = {10.0f, 9.0f, 10.0f};
    camera_.target = {0.0f, 0.0f, 0.0f};
    camera_.up = {0.0f, 1.0f, 0.0f};
    camera_.fovy = 45.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
    objects_.push_back({"Cube", {0.0f, 0.5f, 0.0f}, {0,0,0}, {1,1,1}});
    objects_.push_back({"Platform", {0.0f, -0.1f, 0.0f}, {0,0,0}, {5,0.2f,5}});
    projectPath_ = (fs::current_path() / "Projects" / projectName_).string();

    rlImGuiSetup(true);
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    while (!WindowShouldClose() && !quitRequested_) {
        if (sceneHovered_ && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            DisableCursor();
            UpdateCamera(&camera_, CAMERA_FREE);
        } else {
            EnableCursor();
        }

        BeginDrawing();
        ClearBackground(Color{25, 29, 36, 255});
        drawScene();
        drawEditorUI();
        EndDrawing();
    }
    rlImGuiShutdown();
    UnloadRenderTexture(viewport_);
    CloseWindow();
    return 0;
}

void EditorApplication::drawScene() {
    BeginTextureMode(viewport_);
    ClearBackground(Color{38, 45, 55, 255});
    BeginMode3D(camera_);
    DrawGrid(40, 1.0f);
    for (std::size_t i = 0; i < objects_.size(); ++i) {
        const auto& o = objects_[i];
        const Vector3 size{std::max(0.05f, o.scale.x), std::max(0.05f, o.scale.y), std::max(0.05f, o.scale.z)};
        rlPushMatrix();
        rlTranslatef(o.position.x, o.position.y, o.position.z);
        rlRotatef(o.rotation.y, 0.0f, 1.0f, 0.0f);
        rlRotatef(o.rotation.x, 1.0f, 0.0f, 0.0f);
        rlRotatef(o.rotation.z, 0.0f, 0.0f, 1.0f);
        DrawCubeV({0.0f,0.0f,0.0f}, size, i == static_cast<std::size_t>(selected_) ? objectColor(static_cast<int>(i)) : Color{105, 139, 164, 255});
        DrawCubeWiresV({0.0f,0.0f,0.0f}, size, Color{20, 24, 30, 255});
        rlPopMatrix();
    }
    EndMode3D();
    EndTextureMode();
}

void EditorApplication::drawEditorUI() {
    rlImGuiBegin();
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Save Scene", "Ctrl+S")) saveScene();
            if (ImGui::MenuItem("Load Scene")) loadScene();
            ImGui::Separator();
            if (ImGui::MenuItem("Quit")) quitRequested_ = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Window")) {
            ImGui::MenuItem("Project Manager", nullptr, &showProjectManager_);
            ImGui::EndMenu();
        }
        ImGui::SameLine();
        ImGui::TextDisabled("PACE Engine %s", PACE_ENGINE_VERSION);
        ImGui::EndMainMenuBar();
    }

    ImGui::Begin("Scene View");
    sceneHovered_ = ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows);
    ImGui::TextDisabled("Right mouse: free camera");
    const ImVec2 available = ImGui::GetContentRegionAvail();
    if (available.x > 10.0f && available.y > 10.0f) {
        rlImGuiImageRenderTextureFit(&viewport_, true);
    }
    ImGui::End();

    ImGui::Begin("Hierarchy");
    drawHierarchy();
    ImGui::End();

    ImGui::Begin("Inspector");
    drawInspector();
    ImGui::End();

    if (showProjectManager_) {
        ImGui::Begin("Project Manager", &showProjectManager_);
        drawProjectManager();
        ImGui::End();
    }

    ImGui::Begin("Console");
    drawConsole();
    ImGui::End();

    ImGui::Begin("Scene Controls");
    if (ImGui::Button("Play")) { playing_ = true; paused_ = false; status_ = "Preview state: playing."; }
    ImGui::SameLine();
    if (ImGui::Button("Pause")) { if (playing_) paused_ = !paused_; status_ = paused_ ? "Preview state: paused." : "Preview state: playing."; }
    ImGui::SameLine();
    if (ImGui::Button("Stop")) { playing_ = false; paused_ = false; status_ = "Preview state: stopped."; }
    ImGui::SameLine();
    if (ImGui::Button("Save")) saveScene();
    ImGui::End();

    ImGui::Begin("Assets");
    ImGui::Text("Project: %s", projectName_.c_str());
    ImGui::TextDisabled("Imported models, materials, textures and scripts will appear here.");
    ImGui::End();
    rlImGuiEnd();
}

void EditorApplication::drawHierarchy() {
    if (ImGui::Button("+ Cube")) {
        objects_.push_back({"Cube " + std::to_string(objects_.size()), {0,0.5f,0}, {0,0,0}, {1,1,1}});
        selected_ = static_cast<int>(objects_.size()) - 1;
    }
    ImGui::SameLine();
    if (ImGui::Button("- Delete") && !objects_.empty() && selected_ >= 0 && selected_ < static_cast<int>(objects_.size())) {
        objects_.erase(objects_.begin() + selected_);
        selected_ = std::clamp(selected_, 0, std::max(0, static_cast<int>(objects_.size()) - 1));
    }
    for (int i = 0; i < static_cast<int>(objects_.size()); ++i) {
        if (ImGui::Selectable(objects_[static_cast<std::size_t>(i)].name.c_str(), selected_ == i)) selected_ = i;
    }
}

void EditorApplication::drawInspector() {
    if (objects_.empty() || selected_ < 0 || selected_ >= static_cast<int>(objects_.size())) {
        ImGui::TextDisabled("Select an object to inspect.");
        return;
    }
    auto& object = objects_[static_cast<std::size_t>(selected_)];
    char name[128]{};
    std::snprintf(name, sizeof(name), "%s", object.name.c_str());
    if (ImGui::InputText("Name", name, sizeof(name))) object.name = name;
    ImGui::SeparatorText("Transform");
    ImGui::DragFloat3("Position", &object.position.x, 0.05f);
    ImGui::DragFloat3("Rotation", &object.rotation.x, 1.0f);
    ImGui::DragFloat3("Scale", &object.scale.x, 0.05f, 0.01f, 100.0f);
}

void EditorApplication::drawProjectManager() {
    ImGui::TextWrapped("Create independent game projects managed by PACE.");
    ImGui::InputText("Project name", newProjectName_, sizeof(newProjectName_));
    if (ImGui::Button("Create Project")) createProject();
    ImGui::Separator();
    ImGui::Text("Current: %s", projectName_.c_str());
    ImGui::TextWrapped("%s", projectPath_.c_str());
}

void EditorApplication::drawConsole() {
    ImGui::TextWrapped("%s", status_.c_str());
    ImGui::TextDisabled("Editor diagnostics will be streamed here.");
}

void EditorApplication::createProject() {
    std::string name(newProjectName_);
    if (name.empty() || name.find_first_of(R"(< > : " / \\ | ? *)") != std::string::npos) {
        status_ = "Project name is empty or contains invalid characters.";
        return;
    }
    try {
        fs::path path = fs::current_path() / "Projects" / name;
        fs::create_directories(path / "Assets");
        fs::create_directories(path / "Scenes");
        fs::create_directories(path / "Scripts");
        json metadata{{"name", name}, {"engine", "PACE"}, {"version", PACE_ENGINE_VERSION}};
        std::ofstream(path / "project.pace") << metadata.dump(2);
        projectName_ = name;
        projectPath_ = path.string();
        status_ = "Created project: " + name;
    } catch (const std::exception& e) {
        status_ = std::string("Project creation failed: ") + e.what();
    }
}

void EditorApplication::saveScene() {
    try {
        fs::path path = fs::path(projectPath_) / "Scenes" / "Main.scene.json";
        fs::create_directories(path.parent_path());
        json scene;
        scene["project"] = projectName_;
        scene["objects"] = json::array();
        for (const auto& o : objects_) {
            scene["objects"].push_back({
                {"name", o.name},
                {"position", {o.position.x,o.position.y,o.position.z}},
                {"rotation", {o.rotation.x,o.rotation.y,o.rotation.z}},
                {"scale", {o.scale.x,o.scale.y,o.scale.z}}
            });
        }
        std::ofstream(path) << scene.dump(2);
        status_ = "Scene saved: " + path.string();
    } catch (const std::exception& e) {
        status_ = std::string("Scene save failed: ") + e.what();
    }
}

void EditorApplication::loadScene() {
    try {
        fs::path path = fs::path(projectPath_) / "Scenes" / "Main.scene.json";
        std::ifstream input(path);
        if (!input) { status_ = "No saved scene found for this project."; return; }
        json scene;
        input >> scene;
        std::vector<SceneObject> loaded;
        for (const auto& item : scene.at("objects")) {
            const auto p = item.at("position");
            const auto r = item.at("rotation");
            const auto s = item.at("scale");
            loaded.push_back({item.at("name").get<std::string>(),
                {p[0],p[1],p[2]}, {r[0],r[1],r[2]}, {s[0],s[1],s[2]}});
        }
        objects_ = std::move(loaded);
        selected_ = 0;
        status_ = "Scene loaded.";
    } catch (const std::exception& e) {
        status_ = std::string("Scene load failed: ") + e.what();
    }
}
}
