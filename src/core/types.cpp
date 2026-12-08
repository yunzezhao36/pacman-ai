#include "core/types.hpp"

const Dir DIRS[4] = {Dir::UP, Dir::DOWN, Dir::LEFT, Dir::RIGHT};

Pos neighbor(Pos p, Dir d) {
    switch (d) {
        case Dir::UP:    return {p.r - 1, p.c};
        case Dir::DOWN:  return {p.r + 1, p.c};
        case Dir::LEFT:  return {p.r, p.c - 1};
        case Dir::RIGHT: return {p.r, p.c + 1};
        default:         return p;
    }
}

Dir opposite(Dir d) {
    switch (d) {
        case Dir::UP:    return Dir::DOWN;
        case Dir::DOWN:  return Dir::UP;
        case Dir::LEFT:  return Dir::RIGHT;
        case Dir::RIGHT: return Dir::LEFT;
        default:         return Dir::NONE;
    }
}