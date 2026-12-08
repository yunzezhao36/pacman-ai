#ifndef SCREENS_MAPSELECTSCREEN_HPP
#define SCREENS_MAPSELECTSCREEN_HPP

#include <string>
#include <vector>
#include "raylib.h"
#include "app/screen.hpp"
#include "core/map.hpp"
#include "render/renderer.hpp"
#include "screens/gamescreen.hpp"

class App;

struct MapCard {
    std::string name;
    std::string path;
    Map map;
    bool ok = false;
    std::string error;
    Renderer renderer; 
};

class MapSelectScreen : public Screen {
public:
    MapSelectScreen(App& app, GameMode mode, const std::string& currentPath);
    void update(float dt) override;
    void draw() override;

private:
    void loadCards();
    void layoutPage(); 
    Rectangle cardRect(int slot) const;
    int pageCount() const;
    int hoveredCard() const;
    void drawCard(const MapCard& card, Rectangle rect, bool hovered) const;

    App& app;
    GameMode mode; 
    std::string currentPath;
    std::vector<MapCard> cards;
    int page = 0;

    static constexpr int COLS = 4;
    static constexpr int ROWS = 2;
    static constexpr int PER_PAGE = COLS * ROWS;
    static constexpr float CARD_W = 280;
    static constexpr float CARD_H = 300;
    static constexpr float GAP = 25;
    static constexpr float TOP = 110;
};

#endif