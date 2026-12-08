#include "ai/pathfinding.hpp"

std::vector<int> bfsDistances(const Map& map, const std::vector<Pos>& sources) {
    std::vector<int> distance(map.cols() * map.rows(), -1);
    std::queue<Pos> start_queue;
    for (const Pos& source : sources) {
        if (map.ghostWalkable(source) && distance[map.index(source)] == -1) {
            distance[map.index(source)] = 0;
            start_queue.push(source);
        }
    }
    while(!start_queue.empty()) {
        Pos current = start_queue.front();
        start_queue.pop();
        for (Dir dirct : DIRS) {
            Pos n = neighbor(current, dirct);
            if (map.ghostWalkable(n)&& distance[map.index(n)] == -1) {
                distance[map.index(n)] = distance[map.index(current)] + 1;
                start_queue.push(n);
            }
        }
    }
    return distance;
}