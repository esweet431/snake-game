#pragma once

#include <memory>

namespace snake_editor {

class EditorWindow {
public:
    EditorWindow();
    ~EditorWindow();

    EditorWindow(const EditorWindow&) = delete;
    EditorWindow& operator=(const EditorWindow&) = delete;

    /// Initialize SDL2 window, renderer, and Dear ImGui context.
    /// Returns false on failure.
    bool init();

    /// Run the editor event loop (blocks until window is closed).
    void run();

    /// Tear down ImGui, SDL2 renderer, and window.
    void shutdown();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace snake_editor
