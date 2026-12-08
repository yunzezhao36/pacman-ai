#include "screens/gamescreen.hpp"
#include "screens/menuscreen.hpp"
#include "screens/mapselectscreen.hpp"
#include "app/app.hpp"
#include "app/humancontroller.hpp"
#include "ai/lookaheadcontroller.hpp"
#include <filesystem>
#include <memory>
#include <random>
#include <string>
#include "raylib.h"
#include "raygui.h"

GameScreen::GameScreen(App& app, GameMode mode, const std::string& mapPath)
    : app(app), mode(mode), mapPath(mapPath) {
    mapName = std::filesystem::path(mapPath).stem().string();

    loaded = map.load(mapPath, loadError);
    if (!loaded) return;

    table.build(map);
    renderer.fit(map, {20, 20, App::SIDEBAR_X - 40.0f, App::H - 40.0f});

    if (mode == GameMode::Human) {
        controller = std::make_unique<HumanController>();
    } else {
        auto lookahead = std::make_unique<LookaheadController>((int)depth);
        ai = lookahead.get();
        controller = std::move(lookahead);
    }
    restart();
}

void GameScreen::restart() {
    state = std::make_unique<GameState>(map, table, std::random_device{}());
    controller->reset();
    accumulator = 0;
}

void GameScreen::togglePlay() {
    if (!loaded) return;
    if (state->won() || state->lost()) {
        restart();
        paused = false;
    } else {
        paused = !paused;
    }
}

void GameScreen::changeDepth(int delta) {
    int d = (int)depth + delta;
    if (d < MIN_DEPTH) d = MIN_DEPTH;
    if (d > MAX_DEPTH) d = MAX_DEPTH;
    depth = (float)d;
}

void GameScreen::update(float dt) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        app.changeScreen(std::make_unique<MenuScreen>(app));
        return;
    }
    if (!loaded) return;

    if (IsKeyPressed(KEY_R)) restart();
    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_SPACE)) togglePlay();
    if (IsKeyPressed(KEY_H)) showDebug = !showDebug;

    if (ai) {
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressedRepeat(KEY_EQUAL) ||
            IsKeyPressed(KEY_KP_ADD) || IsKeyPressedRepeat(KEY_KP_ADD))
            changeDepth(+1);
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressedRepeat(KEY_MINUS) ||
            IsKeyPressed(KEY_KP_SUBTRACT) || IsKeyPressedRepeat(KEY_KP_SUBTRACT))
            changeDepth(-1);
    }

    controller->update();
    if (ai) ai->setDepth((int)depth);

    if (paused || state->won() || state->lost()) return;

    accumulator += dt;
    if (accumulator > 4 * TICK) accumulator = 4 * TICK;
    while (accumulator >= TICK) {
        Dir d = controller->decide(*state);
        state->step(d);
        accumulator -= TICK;
    }
}

void GameScreen::draw() {
    if (loaded) {
        renderer.drawMap(map, state.get());
        renderer.drawActors(*state);
        if (ai && showDebug) renderer.drawAIDebug(*controller->debug());
    }
    drawSidebar();
}

void GameScreen::drawSidebar() {
    float x = App::SIDEBAR_X;
    DrawText(mode == GameMode::Human ? "PLAY MODE" : "AI MODE", x, 30, 30, YELLOW);
    DrawText(TextFormat("Map: %s", mapName.c_str()), x, 64, 18, GRAY); 

    if (!loaded) {
        DrawText("Failed to load map:", 40, 40, 24, RED);
        DrawText(loadError.c_str(), 40, 75, 20, RED);
    } else {
        DrawText(TextFormat("Score: %d", state->score), x, 90, 24, RAYWHITE);
        DrawText(TextFormat("Lives: %d", state->lives), x, 120, 24, RAYWHITE);
        DrawText(TextFormat("Pellets: %d", state->pelletsLeft), x, 150, 24, RAYWHITE);
        if (state->frightenedTicks > 0)
            DrawText(TextFormat("POWER: %.1fs", state->frightenedTicks * TICK), x, 180, 24, SKYBLUE);

        if (ai) {
            DrawText(TextFormat("Depth: %d", (int)depth), x, 222, 22, RAYWHITE);
            if (GuiButton({x, 252, 36, 28}, "-")) changeDepth(-1);
            GuiSliderBar({x + 44, 254, 172, 24}, nullptr, nullptr, &depth, MIN_DEPTH, MAX_DEPTH);
            depth = (float)(int)(depth + 0.5f);
            if (GuiButton({x + 224, 252, 36, 28}, "+")) changeDepth(+1);

            const AIDebugInfo* info = controller->debug();
            DrawText(TextFormat("Nodes: %ld", info->nodes), x, 295, 20, LIGHTGRAY);
            DrawText(TextFormat("Think: %.2f ms", info->ms), x, 320, 20, LIGHTGRAY);
            const char* names[4] = {"Up", "Down", "Left", "Right"};
            for (int i = 0; i < 4; i++) {
                if (info->dirValid[i])
                    DrawText(TextFormat("%-6s %8.2f", names[i], info->dirCost[i]), x, 355 + i * 24, 20, LIGHTGRAY);
                else
                    DrawText(TextFormat("%-6s    wall", names[i]), x, 355 + i * 24, 20, DARKGRAY);
            }
        }

        if (state->won())       DrawText("YOU WIN!",  x, 470, 24, GREEN);
        else if (state->lost()) DrawText("GAME OVER", x, 470, 24, RED);
        else if (paused)        DrawText("PAUSED",    x, 470, 24, ORANGE);

        const char* playLabel = (state->won() || state->lost()) ? "Restart" : (paused ? "Start" : "Pause");
        if (GuiButton({x, 662, 125, 40}, playLabel)) togglePlay();
    }

    DrawText("Arrows/WASD move\nP/Space start/pause\nR restart  +/- AI depth\nH toggle AI arrows\nESC menu", x, 530, 18, GRAY);

    if (GuiButton({x + 135, 662, 125, 40}, "Select Map"))
        app.changeScreen(std::make_unique<MapSelectScreen>(app, mode, mapPath));

    if (GuiButton({x, App::H - 80.0f, 260, 50}, "Back to Menu"))
        app.changeScreen(std::make_unique<MenuScreen>(app));
}