#include "screens/menuscreen.hpp"
#include "screens/gamescreen.hpp"
#include "app/app.hpp"
#include <memory>
#include <string>

#include "raylib.h"
#include "raygui.h"

#ifndef ASSETS_DIR
#define ASSETS_DIR "assets/"
#endif

MenuScreen::MenuScreen(App& app) : app(app) {}

void MenuScreen::update(float) {}

void MenuScreen::draw() {
    const char* title = "PAC-MAN AI LAB";
    int tw = MeasureText(title, 60);
    DrawText(title, (App::W - tw) / 2, 160, 60, YELLOW);

    const std::string defaultMap = std::string(ASSETS_DIR) + "maps/default.txt";
    float x = App::W / 2.0f - 150, y = 320;
    if (GuiButton({x, y, 300, 60}, "Play"))
        app.changeScreen(std::make_unique<GameScreen>(app, GameMode::Human, defaultMap));
    if (GuiButton({x, y + 90, 300, 60}, "AI Play"))
        app.changeScreen(std::make_unique<GameScreen>(app, GameMode::AI, defaultMap));
    if (GuiButton({x, y + 180, 300, 60}, "Quit"))
        app.quit();
}