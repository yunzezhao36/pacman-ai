#include "render/renderer.hpp"
#include "ai/lookaheadcontroller.hpp"

#include <algorithm>
#include <cmath>

void Renderer::fit(const Map& map, Rectangle area) {
    cell = std::min(area.width / map.cols(), area.height / map.rows());
    float w = cell * map.cols(), h = cell * map.rows();
    origin = {area.x + (area.width - w) / 2, area.y + (area.height - h) / 2};   // 居中
}

Vector2 Renderer::tileCenter(Pos p) const {
    return {origin.x + (p.c + 0.5f) * cell, origin.y + (p.r + 0.5f) * cell};
}

Pos Renderer::screenToTile(Vector2 s) const {
    return {(int)std::floor((s.y - origin.y) / cell), (int)std::floor((s.x - origin.x) / cell)};
}

void Renderer::drawMap(const Map& map, const GameState* state) const {
    const Color wallColor   = {33, 33, 222, 255};
    const Color pelletColor = {255, 184, 151, 255};
    for (int r = 0; r < map.rows(); r++) {
        for (int c = 0; c < map.cols(); c++) {
            Pos p{r, c};
            if (map.at(p) == Tile::WALL) {
                DrawRectangleRec({origin.x + c * cell, origin.y + r * cell, cell, cell}, wallColor);
                continue;
            }
            if (map.at(p) == Tile::DOOR) {
                DrawRectangleRec({origin.x + c * cell, origin.y + r * cell + cell * 0.4f, cell, cell * 0.2f}, PINK);
                continue;
            }
            int kind = state ? state->pellets[map.index(p)]
                             : (map.at(p) == Tile::PELLET ? 1 : map.at(p) == Tile::POWER ? 2 : 0);
            if (kind == 1) DrawCircleV(tileCenter(p), cell * 0.12f, pelletColor);
            if (kind == 2) DrawCircleV(tileCenter(p), cell * 0.30f, pelletColor);
        }
    }
}

void Renderer::drawActors(const GameState& s) const {
    float facing = 0;
    switch (s.pacDir) {
        case Dir::DOWN: facing = 90;  break;
        case Dir::LEFT: facing = 180; break;
        case Dir::UP:   facing = 270; break;
        default:        facing = 0;
    }
    float mouth = 5 + 35 * std::fabs(std::sin(GetTime() * 10));
    DrawCircleSector(tileCenter(s.pac), cell * 0.45f, facing + mouth, facing + 360 - mouth, 32, YELLOW);
    const Color colors[4] = {RED, PINK, SKYBLUE, ORANGE};
    for (size_t i = 0; i < s.ghosts.size(); i++) {
        Vector2 g = tileCenter(s.ghosts[i].pos);
        float r = cell * 0.42f;
        Color col = colors[i % 4];
        if (s.ghosts[i].frightened) {
            bool flashing = s.frightenedTicks < 16 && (s.frightenedTicks / 2) % 2 == 0;   // 最后 2 秒闪烁
            col = flashing ? WHITE : DARKBLUE;
        }
        DrawCircleV({g.x, g.y - r * 0.15f}, r, col);
        DrawRectangleV({g.x - r, g.y - r * 0.15f}, {2 * r, r * 1.1f}, col);
        DrawCircleV({g.x - r * 0.35f, g.y - r * 0.25f}, r * 0.25f, WHITE);
        DrawCircleV({g.x + r * 0.35f, g.y - r * 0.25f}, r * 0.25f, WHITE);
    }
}

void Renderer::drawAIDebug(const AIDebugInfo& info) const {
    int best = -1;
    for (int i = 0; i < 4; i++)
        if (info.dirValid[i] && (best < 0 || info.dirCost[i] < info.dirCost[best])) best = i;

    Vector2 from = tileCenter(info.origin);
    for (int i = 0; i < 4; i++) {
        if (!info.dirValid[i]) continue;
        Vector2 to = tileCenter(neighbor(info.origin, DIRS[i]));
        Color col = (i == best) ? GREEN
                  : (info.dirCost[i] >= LookaheadController::DEATH_COST ? RED : GRAY);
        DrawLineEx(from, to, cell * 0.12f, Fade(col, 0.8f));
        DrawCircleV(to, cell * 0.15f, col);
        DrawText(TextFormat("%.1f", info.dirCost[i]), (int)to.x + 4, (int)to.y - 18, 14, col);
    }
}

void Renderer::drawSpawns(const Map& map) const {
    for (int r = 0; r < map.rows(); r++) {
        for (int c = 0; c < map.cols(); c++) {
            Pos p{r, c};
            if (map.at(p) == Tile::PAC_SPAWN)
                DrawCircleV(tileCenter(p), cell * 0.45f, YELLOW);
            if (map.at(p) == Tile::GHOST_SPAWN)
                DrawRectangleRec({origin.x + c * cell + cell * 0.1f, origin.y + r * cell + cell * 0.1f,
                                  cell * 0.8f, cell * 0.8f}, RED);
        }
    }
}