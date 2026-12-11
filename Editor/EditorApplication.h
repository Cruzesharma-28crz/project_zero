#pragma once
#include <string>
#include <vector>
#include <raylib.h>

namespace pace::editor {
struct SceneObject {
    std::string name;
    Vector3 position{0.0f, 0.5f, 0.0f};
    Vector3 rotation{0.0f, 0.0f, 0.0f};
    Vector3 scale{1.0f, 1.0f, 1.0f};
};

class EditorApplication {
public:
    int run();
private:
    void drawScene();
    void drawEditorUI();
    void drawHierarchy();
    void drawInspector();
    void drawProjectManager();
    void drawConsole();
    void saveScene();
    void loadScene();
    void createProject();
    std::vector<SceneObject> objects_;
    RenderTexture2D viewport_{};
    int selected_ = 0;
    Camera3D camera_{};
    std::string projectName_ = "UntitledProject";
    std::string projectPath_;
    std::string status_ = "PACE Engine ready.";
    bool playing_ = false;
    bool paused_ = false;
    bool showProjectManager_ = true;
    bool quitRequested_ = false;
    bool sceneHovered_ = false;
    char newProjectName_[128] = "MyGame";
};
}
