#include "editor_window.h"

#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "Snake Game — launching editor..." << std::endl;

    snake_editor::EditorWindow editor;

    if (!editor.init()) {
        std::cerr << "Failed to initialize editor window" << std::endl;
        return 1;
    }

    editor.run();
    return 0;
}
