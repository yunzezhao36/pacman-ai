#ifndef AI_DISTANCETABLE_HPP
#define AI_DISTANCETABLE_HPP

#include <vector>
#include "core/map.hpp"

class DistanceTable {
public:
    void build(const Map& map);
    int dist(Pos a, Pos b) const;
    int maxDistance() const;

private:
    int cols_ = 0;
    int cells_ = 0;
    int maxDist_ = 0;
    std::vector<int> table_;
};

#endif