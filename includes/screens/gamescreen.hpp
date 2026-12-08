#ifndef SCREENS_GAMESCREEN_HPP
#define SCREENS_GAMESCREEN_HPP

#include <memory>
#include <string>
#include "app/screen.hpp"
#include "core/map.hpp"
#include "core/gamestate.hpp"
#include "ai/distancetable.hpp"
#include "ai/controller.hpp"
#include "render/renderer.hpp"

class App;
class LookaheadController;

enum class GameMode { Human, AI };

class GameScreen : public Screen {
public:
    GameScreen(App& app, GameMode mode, const std::string& mapPath);
    void update(float dt) override;
    void draw() override;

private:
    void restart();
    void drawSidebar();
    void changeDepth(int delta);
    void togglePlay();

    App& app;
    GameMode mode;
    std::string mapPath;
    std::string mapName; 
    Map map;
    DistanceTable table;
    std::unique_ptr<GameState> state;
    std::unique_ptr<Controller> controller;
    LookaheadController* ai = nullptr;
    Renderer renderer;
    bool loaded = false;
    std::string loadError;

    float accumulator = 0;
    bool paused = true; 
    bool showDebug = true;
    float depth = 8;

    static constexpr int MIN_DEPTH = 1;
    static constexpr int MAX_DEPTH = 12;
    static constexpr float TICK = 0.125f;
};

#endif