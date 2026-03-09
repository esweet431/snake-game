#define SDL_MAIN_HANDLED
#include "editor_window.h"

#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>

#include <iostream>

namespace snake_editor {

struct EditorWindow::Impl {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = false;
};

EditorWindow::EditorWindow() : impl_(std::make_unique<Impl>()) {}

EditorWindow::~EditorWindow() {
    shutdown();
}

bool EditorWindow::init() {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    impl_->window = SDL_CreateWindow(
        "Snake Game Editor",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    if (!impl_->window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        return false;
    }

    impl_->renderer = SDL_CreateRenderer(
        impl_->window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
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
    return true;
}

void EditorWindow::run() {
    while (impl_->running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);

            if (event.type == SDL_QUIT) {
                impl_->running = false;
            }
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(impl_->window)) {
                impl_->running = false;
            }
        }

        // Start ImGui frame
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        // --- Editor UI ---
        ImGui::Begin("Editor");
        ImGui::Text("Welcome to Snake Game Editor");
        ImGui::Separator();
        ImGui::TextWrapped(
            "This is the proof-of-concept editor window. "
            "The level editor UI will be built on top of this foundation."
        );
        ImGui::Spacing();
        if (ImGui::Button("Close")) {
            impl_->running = false;
        }
        ImGui::End();

        // Render
        ImGui::Render();

        SDL_SetRenderDrawColor(impl_->renderer, 45, 45, 48, 255);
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

} // namespace snake_editor
