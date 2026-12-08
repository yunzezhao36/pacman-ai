#include "ai/distancetable.hpp"
#include "ai/pathfinding.hpp"

void DistanceTable::build(const Map& map) {
    cols_  = map.cols();
    cells_ = map.rows() * map.cols();
    maxDist_ = 0;
    table_.assign(cells_ * cells_, -1);

    for (int r = 0; r < map.rows(); r++) {
        for (int c = 0; c < map.cols(); c++) {
            Pos a{r, c};
            if (!map.ghostWalkable(a)) continue;
            std::vector<int> d = bfsDistances(map, {a});
            int base = map.index(a) * cells_;
            for (int i = 0; i < cells_; i++) {
                table_[base + i] = d[i];
                if (d[i] > maxDist_) maxDist_ = d[i];
            }
        }
    }
}

int DistanceTable::maxDistance() const { return maxDist_; }

int DistanceTable::dist(Pos a, Pos b) const {
    int ia = a.r * cols_ + a.c;
    int ib = b.r * cols_ + b.c;
    return table_[ia * cells_ + ib];
}