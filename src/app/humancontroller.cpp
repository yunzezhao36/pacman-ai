#include "app/humancontroller.hpp"
#include "raylib.h"

void HumanController::update() {
    if (IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) wanted_ = Dir::UP;
    if (IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) wanted_ = Dir::DOWN;
    if (IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) wanted_ = Dir::LEFT;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) wanted_ = Dir::RIGHT;
}

void HumanController::reset() { wanted_ = Dir::NONE; }

Dir HumanController::decide(const GameState&) { return wanted_; }