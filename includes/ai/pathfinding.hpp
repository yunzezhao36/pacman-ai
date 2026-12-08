#ifndef AI_PATHFINDING_HPP
#define AI_PATHFINDING_HPP

#include <vector>
#include <queue>
#include "core/map.hpp"

std::vector<int> bfsDistances(const Map& map, const std::vector<Pos>& sources);

#endif