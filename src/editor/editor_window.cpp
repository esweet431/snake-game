#define SDL_MAIN_HANDLED
#include "editor_window.h"

#include "level_data.h"

#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>

namespace snake_editor {

enum class EditorTool { PlaceWall, PlaceFoodSpawn, PlaceSnakeStart, Eraser };

struct EditorWindow::Impl {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = false;

    // Level state
    LevelData level;
    EditorTool currentTool = EditorTool::PlaceWall;
    int snakeDirIndex = 3;  // Up=0 Down=1 Left=2 Right=3

    // Grid display
    float baseCellSize = 24.0f;
    float zoom = 1.0f;
    float scrollX = 10.0f;
    float scrollY = 10.0f;

    // Grid size editing
    int newWidth = 20;
    int newHeight = 15;

    // UI buffers
    char levelNameBuf[128] = "Untitled";
    char filePathBuf[512] = "";
    char statusMsg[256] = "Ready";

    // Hover info
    int hoverX = -1;
    int hoverY = -1;

    // Popup triggers
    bool showSavePopup = false;
    bool showLoadPopup = false;

    void renderMenuBar();
    void renderToolbar();
    void renderGridEditor();
    void renderProperties();
    void renderStatusBar();
    void renderPopups();
    void newLevel();

    SnakeDirection selectedDirection() const {
        switch (snakeDirIndex) {
            case 0:
                return SnakeDirection::Up;
            case 1:
                return SnakeDirection::Down;
            case 2:
                return SnakeDirection::Left;
            default:
                return SnakeDirection::Right;
        }
    }

    static ImU32 cellColor(CellType type) {
        switch (type) {
            case CellType::Wall:
                return IM_COL32(139, 119, 101, 255);
            case CellType::FoodSpawn:
                return IM_COL32(50, 205, 50, 255);
            case CellType::SnakeStart:
                return IM_COL32(65, 135, 255, 255);
            default:
                return IM_COL32(45, 45, 48, 255);
        }
    }

    static const char* cellTypeName(CellType type) {
        switch (type) {
            case CellType::Wall:
                return "Wall";
            case CellType::FoodSpawn:
                return "Food Spawn";
            case CellType::SnakeStart:
                return "Snake Start";
            default:
                return "Empty";
        }
    }

    static const char* directionName(SnakeDirection dir) {
        switch (dir) {
            case SnakeDirection::Up:
                return "Up";
            case SnakeDirection::Down:
                return "Down";
            case SnakeDirection::Left:
                return "Left";
            case SnakeDirection::Right:
                return "Right";
        }
        return "Right";
    }
};

// --- EditorWindow lifecycle ---

EditorWindow::EditorWindow() : impl_(std::make_unique<Impl>()) {}

EditorWindow::~EditorWindow() { shutdown(); }

bool EditorWindow::init() {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    impl_->window = SDL_CreateWindow("Snake Game Level Editor", SDL_WINDOWPOS_CENTERED,
                                     SDL_WINDOWPOS_CENTERED, 1280, 720,
                                     SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!impl_->window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        return false;
    }

    impl_->renderer = SDL_CreateRenderer(
        impl_->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!impl_->renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplSDL2_InitForSDLRenderer(impl_->window, impl_->renderer);
    ImGui_ImplSDLRenderer2_Init(impl_->renderer);

    impl_->running = true;
    std::strncpy(impl_->levelNameBuf, impl_->level.name().c_str(),
                 sizeof(impl_->levelNameBuf) - 1);
    impl_->newWidth = impl_->level.width();
    impl_->newHeight = impl_->level.height();

    return true;
}

void EditorWindow::run() {
    while (impl_->running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) impl_->running = false;
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(impl_->window)) {
                impl_->running = false;
            }
        }

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        ImGuiIO& io = ImGui::GetIO();
        float displayW = io.DisplaySize.x;
        float displayH = io.DisplaySize.y;

        // Main menu bar
        float menuH = 0;
        if (ImGui::BeginMainMenuBar()) {
            menuH = ImGui::GetWindowSize().y;
            impl_->renderMenuBar();
            ImGui::EndMainMenuBar();
        }

        // Layout constants
        const float toolbarW = 200.0f;
        const float propsW = 250.0f;
        const float statusH = 28.0f;
        const float bodyH = displayH - menuH - statusH;

        // Toolbar (left)
        ImGui::SetNextWindowPos(ImVec2(0, menuH));
        ImGui::SetNextWindowSize(ImVec2(toolbarW, bodyH));
        ImGui::Begin("Tools", nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                         ImGuiWindowFlags_NoCollapse);
        impl_->renderToolbar();
        ImGui::End();

        // Grid editor (center)
        ImGui::SetNextWindowPos(ImVec2(toolbarW, menuH));
        ImGui::SetNextWindowSize(ImVec2(displayW - toolbarW - propsW, bodyH));
        ImGui::Begin("Grid Editor", nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                         ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar |
                         ImGuiWindowFlags_NoScrollWithMouse);
        impl_->renderGridEditor();
        ImGui::End();

        // Properties (right)
        ImGui::SetNextWindowPos(ImVec2(displayW - propsW, menuH));
        ImGui::SetNextWindowSize(ImVec2(propsW, bodyH));
        ImGui::Begin("Properties", nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                         ImGuiWindowFlags_NoCollapse);
        impl_->renderProperties();
        ImGui::End();

        // Status bar
        ImGui::SetNextWindowPos(ImVec2(0, displayH - statusH));
        ImGui::SetNextWindowSize(ImVec2(displayW, statusH));
        ImGui::Begin("##StatusBar", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoScrollbar);
        impl_->renderStatusBar();
        ImGui::End();

        // Save/Load popups
        impl_->renderPopups();

        // Present
        ImGui::Render();
        SDL_SetRenderDrawColor(impl_->renderer, 30, 30, 32, 255);
        SDL_RenderClear(impl_->renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), impl_->renderer);
        SDL_RenderPresent(impl_->renderer);
    }
}

void EditorWindow::shutdown() {
    if (!impl_) return;

    if (impl_->renderer) {
        ImGui_ImplSDLRenderer2_Shutdown();
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();
        SDL_DestroyRenderer(impl_->renderer);
        impl_->renderer = nullptr;
    }

    if (impl_->window) {
        SDL_DestroyWindow(impl_->window);
        impl_->window = nullptr;
    }

    SDL_Quit();
}

// --- Panel rendering ---

void EditorWindow::Impl::renderMenuBar() {
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New", "Ctrl+N")) newLevel();
        if (ImGui::MenuItem("Save...", "Ctrl+S")) showSavePopup = true;
        if (ImGui::MenuItem("Load...", "Ctrl+O")) showLoadPopup = true;
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) running = false;
        ImGui::EndMenu();
    }
}

void EditorWindow::Impl::renderToolbar() {
    ImGui::Text("Placement Tools");
    ImGui::Separator();

    if (ImGui::RadioButton("Wall", currentTool == EditorTool::PlaceWall))
        currentTool = EditorTool::PlaceWall;
    if (ImGui::RadioButton("Food Spawn", currentTool == EditorTool::PlaceFoodSpawn))
        currentTool = EditorTool::PlaceFoodSpawn;
    if (ImGui::RadioButton("Snake Start", currentTool == EditorTool::PlaceSnakeStart))
        currentTool = EditorTool::PlaceSnakeStart;
    if (ImGui::RadioButton("Eraser", currentTool == EditorTool::Eraser))
        currentTool = EditorTool::Eraser;

    if (currentTool == EditorTool::PlaceSnakeStart) {
        ImGui::Spacing();
        ImGui::Text("Direction:");
        const char* dirs[] = {"Up", "Down", "Left", "Right"};
        ImGui::Combo("##dir", &snakeDirIndex, dirs, 4);
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Grid Size");

    ImGui::PushItemWidth(80);
    ImGui::InputInt("Width", &newWidth);
    ImGui::InputInt("Height", &newHeight);
    ImGui::PopItemWidth();

    if (newWidth < 1) newWidth = 1;
    if (newWidth > 200) newWidth = 200;
    if (newHeight < 1) newHeight = 1;
    if (newHeight > 200) newHeight = 200;

    if (ImGui::Button("Resize Grid")) {
        level.resize(newWidth, newHeight);
        std::snprintf(statusMsg, sizeof(statusMsg), "Grid resized to %dx%d", newWidth, newHeight);
    }

    ImGui::Spacing();
    ImGui::Separator();

    if (ImGui::Button("Clear All")) {
        level.clear();
        std::snprintf(statusMsg, sizeof(statusMsg), "Level cleared");
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("View");

    ImGui::SliderFloat("Zoom", &zoom, 0.25f, 4.0f, "%.2fx");

    if (ImGui::Button("Reset View")) {
        scrollX = 10.0f;
        scrollY = 10.0f;
        zoom = 1.0f;
    }
}

void EditorWindow::Impl::renderGridEditor() {
    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    if (canvasSize.x < 50.0f) canvasSize.x = 50.0f;
    if (canvasSize.y < 50.0f) canvasSize.y = 50.0f;

    // Reserve the canvas area for input handling
    ImGui::InvisibleButton("grid_canvas", canvasSize);
    bool isHovered = ImGui::IsItemHovered();

    ImGuiIO& io = ImGui::GetIO();
    ImVec2 mousePos = io.MousePos;
    float cell = baseCellSize * zoom;

    // Determine hovered grid cell
    hoverX = -1;
    hoverY = -1;
    if (isHovered) {
        float localX = mousePos.x - canvasPos.x - scrollX;
        float localY = mousePos.y - canvasPos.y - scrollY;
        int gx = static_cast<int>(std::floor(localX / cell));
        int gy = static_cast<int>(std::floor(localY / cell));
        if (gx >= 0 && gx < level.width() && gy >= 0 && gy < level.height()) {
            hoverX = gx;
            hoverY = gy;
        }

        // Middle-mouse drag to pan
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Middle)) {
            scrollX += io.MouseDelta.x;
            scrollY += io.MouseDelta.y;
        }

        // Scroll wheel to zoom (towards cursor)
        if (io.MouseWheel != 0.0f) {
            float oldZoom = zoom;
            zoom += io.MouseWheel * 0.1f;
            if (zoom < 0.25f) zoom = 0.25f;
            if (zoom > 4.0f) zoom = 4.0f;
            float ratio = zoom / oldZoom;
            float mx = mousePos.x - canvasPos.x;
            float my = mousePos.y - canvasPos.y;
            scrollX = mx - ratio * (mx - scrollX);
            scrollY = my - ratio * (my - scrollY);
        }

        // Left-click to place/erase
        if (hoverX >= 0 && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            switch (currentTool) {
                case EditorTool::PlaceWall:
                    level.setCell(hoverX, hoverY, CellType::Wall);
                    break;
                case EditorTool::PlaceFoodSpawn:
                    level.setCell(hoverX, hoverY, CellType::FoodSpawn);
                    break;
                case EditorTool::PlaceSnakeStart:
                    level.setCell(hoverX, hoverY, CellType::SnakeStart);
                    level.setSnakeDirection(selectedDirection());
                    break;
                case EditorTool::Eraser:
                    level.setCell(hoverX, hoverY, CellType::Empty);
                    break;
            }
        }
    }

    // --- Drawing ---
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 canvasEnd(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y);

    // Canvas background
    dl->AddRectFilled(canvasPos, canvasEnd, IM_COL32(30, 30, 30, 255));
    dl->PushClipRect(canvasPos, canvasEnd, true);

    // Draw cells
    for (int gy = 0; gy < level.height(); gy++) {
        for (int gx = 0; gx < level.width(); gx++) {
            float px = canvasPos.x + scrollX + gx * cell;
            float py = canvasPos.y + scrollY + gy * cell;

            // Cull off-screen cells
            if (px + cell < canvasPos.x || px > canvasEnd.x || py + cell < canvasPos.y ||
                py > canvasEnd.y)
                continue;

            ImVec2 p0(px, py);
            ImVec2 p1(px + cell, py + cell);

            CellType ct = level.getCell(gx, gy);
            dl->AddRectFilled(p0, p1, cellColor(ct));
            dl->AddRect(p0, p1, IM_COL32(70, 70, 70, 255));

            // Direction arrow on snake start cell
            if (ct == CellType::SnakeStart) {
                float cx = px + cell * 0.5f;
                float cy = py + cell * 0.5f;
                float a = cell * 0.3f;
                ImU32 ac = IM_COL32(255, 255, 255, 200);
                switch (level.snakeDirection()) {
                    case SnakeDirection::Up:
                        dl->AddTriangleFilled(ImVec2(cx, cy - a), ImVec2(cx - a, cy + a),
                                              ImVec2(cx + a, cy + a), ac);
                        break;
                    case SnakeDirection::Down:
                        dl->AddTriangleFilled(ImVec2(cx, cy + a), ImVec2(cx - a, cy - a),
                                              ImVec2(cx + a, cy - a), ac);
                        break;
                    case SnakeDirection::Left:
                        dl->AddTriangleFilled(ImVec2(cx - a, cy), ImVec2(cx + a, cy - a),
                                              ImVec2(cx + a, cy + a), ac);
                        break;
                    case SnakeDirection::Right:
                        dl->AddTriangleFilled(ImVec2(cx + a, cy), ImVec2(cx - a, cy - a),
                                              ImVec2(cx - a, cy + a), ac);
                        break;
                }
            }

            // Circle marker on food spawn cell
            if (ct == CellType::FoodSpawn) {
                dl->AddCircle(ImVec2(px + cell * 0.5f, py + cell * 0.5f), cell * 0.3f,
                              IM_COL32(255, 255, 255, 180), 12, 2.0f);
            }
        }
    }

    // Hover highlight
    if (hoverX >= 0 && hoverY >= 0) {
        float hx = canvasPos.x + scrollX + hoverX * cell;
        float hy = canvasPos.y + scrollY + hoverY * cell;
        dl->AddRect(ImVec2(hx, hy), ImVec2(hx + cell, hy + cell), IM_COL32(255, 255, 0, 180),
                    0.0f, 0, 2.0f);
    }

    // Grid border
    float gx0 = canvasPos.x + scrollX;
    float gy0 = canvasPos.y + scrollY;
    dl->AddRect(ImVec2(gx0, gy0), ImVec2(gx0 + level.width() * cell, gy0 + level.height() * cell),
                IM_COL32(120, 120, 120, 255), 0.0f, 0, 2.0f);

    dl->PopClipRect();

    // Tooltip
    if (hoverX >= 0 && hoverY >= 0) {
        ImGui::BeginTooltip();
        ImGui::Text("(%d, %d) %s", hoverX, hoverY, cellTypeName(level.getCell(hoverX, hoverY)));
        ImGui::EndTooltip();
    }
}

void EditorWindow::Impl::renderProperties() {
    ImGui::Text("Level Properties");
    ImGui::Separator();

    ImGui::Text("Name:");
    if (ImGui::InputText("##name", levelNameBuf, sizeof(levelNameBuf))) {
        level.setName(levelNameBuf);
    }

    ImGui::Spacing();
    ImGui::Text("Grid: %d x %d", level.width(), level.height());
    ImGui::Text("Total cells: %d", level.cellCount());
    ImGui::Text("Walls: %d", level.wallCount());
    ImGui::Text("Food Spawn: %s", level.hasFoodSpawn() ? "Yes" : "No");
    ImGui::Text("Snake Start: %s", level.hasSnakeStart() ? "Yes" : "No");

    ImGui::Spacing();
    ImGui::Separator();

    if (hoverX >= 0 && hoverY >= 0) {
        ImGui::Text("Hovered Cell");
        ImGui::Separator();
        ImGui::Text("Position: (%d, %d)", hoverX, hoverY);
        ImGui::Text("Type: %s", cellTypeName(level.getCell(hoverX, hoverY)));
    } else {
        ImGui::TextDisabled("Hover over grid for cell info");
    }

    ImGui::Spacing();
    ImGui::Separator();

    if (level.hasSnakeStart()) {
        ImGui::Text("Snake Start");
        ImGui::Text("  Position: (%d, %d)", level.snakeStartX(), level.snakeStartY());
        ImGui::Text("  Direction: %s", directionName(level.snakeDirection()));
    }

    if (level.hasFoodSpawn()) {
        ImGui::Text("Food Spawn");
        ImGui::Text("  Position: (%d, %d)", level.foodSpawnX(), level.foodSpawnY());
    }
}

void EditorWindow::Impl::renderStatusBar() {
    ImGui::Text("%s", statusMsg);
    if (hoverX >= 0 && hoverY >= 0) {
        ImGui::SameLine(ImGui::GetWindowWidth() - 150);
        ImGui::Text("Cell: (%d, %d)", hoverX, hoverY);
    }
}

void EditorWindow::Impl::renderPopups() {
    if (showSavePopup) {
        ImGui::OpenPopup("Save Level");
        showSavePopup = false;
    }
    if (showLoadPopup) {
        ImGui::OpenPopup("Load Level");
        showLoadPopup = false;
    }

    if (ImGui::BeginPopupModal("Save Level", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Enter file path:");
        ImGui::InputText("##savepath", filePathBuf, sizeof(filePathBuf));
        ImGui::Spacing();
        if (ImGui::Button("Save", ImVec2(120, 0))) {
            level.setName(levelNameBuf);
            if (level.saveToFile(filePathBuf)) {
                std::snprintf(statusMsg, sizeof(statusMsg), "Saved: %s", filePathBuf);
            } else {
                std::snprintf(statusMsg, sizeof(statusMsg), "Save failed: %s", filePathBuf);
            }
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopupModal("Load Level", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Enter file path:");
        ImGui::InputText("##loadpath", filePathBuf, sizeof(filePathBuf));
        ImGui::Spacing();
        if (ImGui::Button("Load", ImVec2(120, 0))) {
            if (level.loadFromFile(filePathBuf)) {
                std::strncpy(levelNameBuf, level.name().c_str(), sizeof(levelNameBuf) - 1);
                levelNameBuf[sizeof(levelNameBuf) - 1] = '\0';
                newWidth = level.width();
                newHeight = level.height();
                scrollX = 10.0f;
                scrollY = 10.0f;
                zoom = 1.0f;
                std::snprintf(statusMsg, sizeof(statusMsg), "Loaded: %s", filePathBuf);
            } else {
                std::snprintf(statusMsg, sizeof(statusMsg), "Load failed: %s", filePathBuf);
            }
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void EditorWindow::Impl::newLevel() {
    level = LevelData(20, 15);
    std::strncpy(levelNameBuf, "Untitled", sizeof(levelNameBuf) - 1);
    levelNameBuf[sizeof(levelNameBuf) - 1] = '\0';
    newWidth = 20;
    newHeight = 15;
    scrollX = 10.0f;
    scrollY = 10.0f;
    zoom = 1.0f;
    std::snprintf(statusMsg, sizeof(statusMsg), "New level created");
}

}  // namespace snake_editor
