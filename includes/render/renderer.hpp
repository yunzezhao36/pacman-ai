#ifndef RENDER_RENDERER_HPP
#define RENDER_RENDERER_HPP

#include "raylib.h"
#include "core/map.hpp"
#include "core/gamestate.hpp"
#include "ai/controller.hpp"

class Renderer {
public:
    void fit(const Map& map, Rectangle area);
    void drawMap(const Map& map, const GameState* state) const;
    void drawActors(const GameState& state) const;
    Vector2 tileCenter(Pos p) const;
    Pos screenToTile(Vector2 s) const;
    void drawAIDebug(const AIDebugInfo& info) const;
    void drawSpawns(const Map& map) const; 

private:
    float cell = 20;
    Vector2 origin{0, 0};
};

#endif