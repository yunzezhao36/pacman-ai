#include "screens/mapselectscreen.hpp"
#include "app/app.hpp"
#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include "raylib.h"
#include "raygui.h"

#ifndef ASSETS_DIR
#define ASSETS_DIR "assets/"
#endif

MapSelectScreen::MapSelectScreen(App& app, GameMode mode, const std::string& currentPath)
    : app(app), mode(mode), currentPath(currentPath) {
    loadCards();

    for (int i = 0; i < (int)cards.size(); i++)
        if (cards[i].path == currentPath) page = i / PER_PAGE;
    layoutPage();
}

static bool isPlayable(const Map& map, std::string& why) {
    int pacs = 0, pellets = 0;
    for (int r = 0; r < map.rows(); r++) {
        for (int c = 0; c < map.cols(); c++) {
            Tile t = map.at({r, c});
            if (t == Tile::PAC_SPAWN) pacs++;
            if (t == Tile::PELLET || t == Tile::POWER) pellets++;
        }
    }
    if (pacs != 1)    { why = "Need exactly 1 Pac-Man spawn"; return false; }
    if (pellets == 0) { why = "No pellets"; return false; }
    return true;
}

void MapSelectScreen::loadCards() {
    namespace fs = std::filesystem;
    const fs::path dir = fs::path(ASSETS_DIR) / "maps";

    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(dir, ec)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt") continue;

        MapCard card;
        card.name = entry.path().stem().string();
        card.path = entry.path().string();
        if (card.map.load(card.path, card.error))
            card.ok = isPlayable(card.map, card.error);
        cards.push_back(card);
    }

    // default 排第一，其余按名字排序
    std::sort(cards.begin(), cards.end(), [](const MapCard& a, const MapCard& b) {
        if (a.name == "default") return b.name != "default";
        if (b.name == "default") return false;
        return a.name < b.name;
    });
}

int MapSelectScreen::pageCount() const {
    return std::max(1, ((int)cards.size() + PER_PAGE - 1) / PER_PAGE);
}

Rectangle MapSelectScreen::cardRect(int slot) const {
    int col = slot % COLS;
    int row = slot / COLS;
    float totalW = COLS * CARD_W + (COLS - 1) * GAP;
    float x0 = (App::W - totalW) / 2;
    return {x0 + col * (CARD_W + GAP), TOP + row * (CARD_H + GAP), CARD_W, CARD_H};
}

void MapSelectScreen::layoutPage() {
    int first = page * PER_PAGE;
    for (int slot = 0; slot < PER_PAGE && first + slot < (int)cards.size(); slot++) {
        MapCard& card = cards[first + slot];
        if (!card.ok) continue;
        Rectangle r = cardRect(slot);
        Rectangle thumb = {r.x + 12, r.y + 12, r.width - 24, r.height - 70};  
        card.renderer.fit(card.map, thumb);
    }
}

int MapSelectScreen::hoveredCard() const {
    Vector2 mouse = GetMousePosition();
    int first = page * PER_PAGE;
    for (int slot = 0; slot < PER_PAGE && first + slot < (int)cards.size(); slot++)
        if (CheckCollisionPointRec(mouse, cardRect(slot))) return first + slot;
    return -1;
}

void MapSelectScreen::update(float) {
    if (IsKeyPressed(KEY_ESCAPE)) { 
        app.changeScreen(std::make_unique<GameScreen>(app, mode, currentPath));
        return;
    }
    if (IsKeyPressed(KEY_LEFT) && page > 0)               { page--; layoutPage(); }
    if (IsKeyPressed(KEY_RIGHT) && page < pageCount() - 1) { page++; layoutPage(); }

    int h = hoveredCard();
    if (h != -1 && cards[h].ok && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        app.changeScreen(std::make_unique<GameScreen>(app, mode, cards[h].path));
}

void MapSelectScreen::drawCard(const MapCard& card, Rectangle rect, bool hovered) const {
    DrawRectangleRec(rect, {28, 28, 40, 255}); 

    if (card.ok) {
        card.renderer.drawMap(card.map, nullptr);          
        card.renderer.drawSpawns(card.map);         
    } else {
        DrawText("Cannot play", rect.x + 20, rect.y + 90, 24, RED);
        DrawText(card.error.c_str(), rect.x + 20, rect.y + 125, 14, RED);
    }

    // 名字居中，下面一行是尺寸
    int nameW = MeasureText(card.name.c_str(), 22);
    DrawText(card.name.c_str(), rect.x + (rect.width - nameW) / 2, rect.y + rect.height - 50, 22, RAYWHITE);
    if (card.ok) {
        const char* size = TextFormat("%d x %d", card.map.cols(), card.map.rows());
        int sizeW = MeasureText(size, 16);
        DrawText(size, rect.x + (rect.width - sizeW) / 2, rect.y + rect.height - 24, 16, GRAY);
    }

    if (hovered && card.ok)              DrawRectangleLinesEx(rect, 4, YELLOW);
    else if (card.path == currentPath)   DrawRectangleLinesEx(rect, 3, GREEN);
    else                                 DrawRectangleLinesEx(rect, 1, DARKGRAY);
}

void MapSelectScreen::draw() {
    const char* title = "SELECT MAP";
    DrawText(title, (App::W - MeasureText(title, 40)) / 2, 30, 40, YELLOW);
    const char* sub = mode == GameMode::Human ? "Play mode - click a map to start" : "AI mode - click a map to start";
    DrawText(sub, (App::W - MeasureText(sub, 18)) / 2, 78, 18, GRAY);

    if (cards.empty())
        DrawText("No maps found in assets/maps", 60, 140, 24, RED);

    int h = hoveredCard();
    int first = page * PER_PAGE;
    for (int slot = 0; slot < PER_PAGE && first + slot < (int)cards.size(); slot++)
        drawCard(cards[first + slot], cardRect(slot), first + slot == h);

    // 翻页（地图超过 8 张时才会出现）
    if (pageCount() > 1) {
        float cx = App::W / 2.0f;
        if (page == 0) GuiDisable();
        if (GuiButton({cx - 140, App::H - 70.0f, 60, 44}, "<")) { page--; layoutPage(); }
        GuiEnable();
        const char* p = TextFormat("%d / %d", page + 1, pageCount());
        DrawText(p, cx - MeasureText(p, 22) / 2, App::H - 58, 22, RAYWHITE);
        if (page == pageCount() - 1) GuiDisable();
        if (GuiButton({cx + 80, App::H - 70.0f, 60, 44}, ">")) { page++; layoutPage(); }
        GuiEnable();
    }

    if (GuiButton({40, App::H - 70.0f, 200, 44}, "Back"))
        app.changeScreen(std::make_unique<GameScreen>(app, mode, currentPath));
}