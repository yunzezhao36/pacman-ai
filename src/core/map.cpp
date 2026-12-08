#include "core/map.hpp"
#include <fstream>
#include <algorithm>

int Map::rows() const { return rows_; }

int Map::cols() const { return cols_; }

int Map::index(Pos p) const { return p.r * cols_ + p.c; } 

bool Map::inBounds(Pos p) const { return p.r >= 0 && p.r < rows_ && p.c >= 0 && p.c < cols_; }

Tile Map::at(Pos p) const { return tiles_[index(p)]; }

void Map::set(Pos p, Tile t) { tiles_[index(p)] = t; }

bool Map::walkable(Pos p) const { return inBounds(p) && at(p) != Tile::WALL && at(p) != Tile::DOOR; }

bool Map::ghostWalkable(Pos p) const { return inBounds(p) && at(p) != Tile::WALL; }

static Tile charToTile(char ch) {
    switch (ch) {
        case '#': return Tile::WALL;
        case '.': return Tile::PELLET;
        case 'o': return Tile::POWER;
        case 'P': return Tile::PAC_SPAWN;
        case 'G': return Tile::GHOST_SPAWN;
        case '-': return Tile::DOOR;
        default:  return Tile::EMPTY;
    }
}

bool Map::load(const std::string& path, std::string& error) {
    std::ifstream in(path);
    if (!in.is_open()) {
        error = "Cannot open file: " + path;
        return false;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) lines.push_back(line);
    }
    if (lines.empty()) {
        error = "Map file is empty: " + path;
        return false;
    }
    const int rows = (int)lines.size();
    const int cols = (int)lines[0].size();
    std::vector<Tile> tiles(rows * cols, Tile::WALL);
    const std::string allowed = "#.o PG-";
    for (int r = 0; r < rows; r++) {
        if ((int)lines[r].size() != cols) {
            error = "Line " + std::to_string(r + 1) + ": length "
                  + std::to_string(lines[r].size()) + ", expected " + std::to_string(cols);
            return false;
        }
        for (int c = 0; c < cols; c++) {
            char ch = lines[r][c];
            if (allowed.find(ch) == std::string::npos) {
                error = "Line " + std::to_string(r + 1) + ", col " + std::to_string(c + 1)
                      + ": unknown character '" + std::string(1, ch) + "'";
                return false;
            }
            tiles[r * cols + c] = charToTile(ch);
        }
    }
    rows_  = rows;
    cols_  = cols;
    tiles_ = std::move(tiles);
    error.clear();
    return true;
}

Pos Map::pacSpawn() const {
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            if (at(Pos{r, c}) == Tile::PAC_SPAWN) return Pos{r, c};
    return Pos{1, 1};
}

std::vector<Pos> Map::ghostSpawns() const {
    std::vector<Pos> result;
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            if (at({r, c}) == Tile::GHOST_SPAWN) result.push_back({r, c});
    return result;
}