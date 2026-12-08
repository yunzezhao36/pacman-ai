#include "app/app.hpp"
#include "screens/menuscreen.hpp"
#include "raylib.h"
#include "raygui.h"

void App::run() {
    InitWindow(W, H, "Pac-Man AI Lab");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
    current = std::make_unique<MenuScreen>(*this);
    while (running && !WindowShouldClose()) {
        current->update(GetFrameTime());
        BeginDrawing();
        ClearBackground(BLACK);
        current->draw();
        EndDrawing();
        if (pending) current = std::move(pending);
    }
    CloseWindow();
}