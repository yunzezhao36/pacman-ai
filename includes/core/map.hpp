#ifndef CORE_MAP_HPP
#define CORE_MAP_HPP

#include <string>
#include <vector>
#include "core/types.hpp"

class Map {
public:
    bool load(const std::string& path, std::string& error);
    int rows() const;
    int cols() const;
    int index(Pos p) const;
    bool inBounds(Pos p) const;
    Tile at(Pos p) const;
    void set(Pos p, Tile t);
    bool walkable(Pos p) const;
    bool ghostWalkable(Pos p) const;
    Pos pacSpawn() const;
    std::vector<Pos> ghostSpawns() const;

private:
    int rows_ = 0;
    int cols_ = 0;
    std::vector<Tile> tiles_;
};

#endif