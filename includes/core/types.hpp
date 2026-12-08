#ifndef CORE_TYPES_HPP
#define CORE_TYPES_HPP

enum class Dir  { NONE, UP, DOWN, LEFT, RIGHT };
enum class Tile { WALL, EMPTY, PELLET, POWER, PAC_SPAWN, GHOST_SPAWN, DOOR };

struct Pos {
    int r = 0, c = 0;
    bool operator==(const Pos& o) const { return r == o.r && c == o.c; }   // 类里的函数，自动 inline
    bool operator!=(const Pos& o) const { return !(*this == o); }
};

Pos neighbor(Pos p, Dir d); 
Dir opposite(Dir d);
extern const Dir DIRS[4];

#endif