#include "editor_window.h"
#include "game_loop.h"

#include <cstring>
#include <iostream>
#include <string>

namespace {

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " [options]\n"
              << "\n"
              << "Options:\n"
              << "  --editor        Launch the level editor (default)\n"
              << "  --play [level]  Play the game (optionally with a level file)\n"
              << "  --help          Show this help message\n";
}

int launchEditor() {
    std::cout << "Snake Game — launching editor..." << std::endl;

    snake_editor::EditorWindow editor;

    if (!editor.init()) {
        std::cerr << "Failed to initialize editor window" << std::endl;
        return 1;
    }

    editor.run();
    return 0;
}

int launchGame(const char* levelFile) {
    if (levelFile) {
        std::cout << "Note: custom level files are not yet supported by the game loop.\n"
                  << "Ignoring '" << levelFile << "' — starting default game.\n";
    }

    std::cout << "Snake Game — launching game..." << std::endl;
    return snake_game::runGame();
}

}  // namespace

int main(int argc, char* argv[]) {
    // Default mode: editor
    if (argc < 2) {
        return launchEditor();
    }

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
            printUsage(argv[0]);
            return 0;
        }

        if (std::strcmp(argv[i], "--editor") == 0) {
            return launchEditor();
        }

        if (std::strcmp(argv[i], "--play") == 0) {
            const char* levelFile = nullptr;
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                levelFile = argv[i + 1];
            }
            return launchGame(levelFile);
        }

        std::cerr << "Unknown option: " << argv[i] << "\n\n";
        printUsage(argv[0]);
        return 1;
    }

    return launchEditor();
}
