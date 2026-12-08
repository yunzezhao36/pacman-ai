#include "ai/lookaheadcontroller.hpp"
#include "ai/distancetable.hpp"
#include <chrono>
#include <climits>
#include <cmath>
#include <limits>

static const double INF = std::numeric_limits<double>::infinity();

static int dirIndex(Dir d) {
    for (int i = 0; i < 4; i++)
        if (DIRS[i] == d) return i;
    return -1;
}

LookaheadController::LookaheadController(int depth) : depth_(depth), rng_(std::random_device{}()) {}

void LookaheadController::setDepth(int depth) { depth_ = depth < 1 ? 1 : depth; }
int LookaheadController::depth() const { return depth_; }
const AIDebugInfo* LookaheadController::debug() const { return &info_; }

std::vector<Dir> LookaheadController::legalMoves(const GameState& s) const {
    std::vector<Dir> moves;
    for (Dir d : DIRS)
        if (s.map->walkable(neighbor(s.pac, d))) moves.push_back(d);
    return moves;
}

Dir LookaheadController::decide(const GameState& state) {
    auto t0 = std::chrono::steady_clock::now();
    nodes_ = 0;
    info_ = AIDebugInfo{};
    info_.origin = state.pac;

    remainWeight_ = FOOD_WEIGHT * state.table->maxDistance() + 1.0;

    GameState root = state;
    root.enterSimulation(rng_());

    Dir best = Dir::NONE;
    double bestCost = INF;
    for (Dir d : legalMoves(root)) {
        GameState next = root;
        next.step(d);
        nodes_++;

        double c;
        if (next.lives < root.lives) c = DEATH_COST;
        else c = stepCost(root, next) + GAMMA * search(next, depth_ - 1);
        if (d == opposite(state.pacDir)) c += REVERSE_PENALTY;

        int k = dirIndex(d);
        info_.dirCost[k] = c;
        info_.dirValid[k] = true;

        bool better = c < bestCost - 1e-9
                   || (std::fabs(c - bestCost) <= 1e-9 && d == state.pacDir);
        if (better) { bestCost = c; best = d; }
    }

    info_.nodes = nodes_;
    info_.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    return best;
}

double LookaheadController::search(const GameState& s, int depth) {
    if (depth <= 0 || s.won() || s.lost()) return leafCost(s);

    double best = INF;
    for (Dir d : legalMoves(s)) {
        GameState next = s;
        next.step(d);
        nodes_++;

        double c;
        if (next.lives < s.lives) c = DEATH_COST;
        else c = stepCost(s, next) + GAMMA * search(next, depth - 1);
        if (c < best) best = c;
    }
    return best;
}

double LookaheadController::stepCost(const GameState& before, const GameState& after) const {
    double cost = 0;

    bool atePellet = after.pelletsLeft < before.pelletsLeft;
    bool atePower  = after.powerLeft < before.powerLeft;

    if (atePellet && !atePower) cost -= EAT_REWARD;
    if (atePower) cost += powerCost(before, after);

    int pelletPoints = atePower ? 50 : (atePellet ? 10 : 0);
    int ghostPoints = (after.score - before.score) - pelletPoints;
    if (ghostPoints > 0) cost -= ghostPoints / 10.0;

    if (after.won()) cost -= WIN_BONUS;

    for (const Ghost& g : after.ghosts) {
        if (g.frightened || after.tick < g.releaseTick) continue;
        int d = after.table->dist(after.pac, g.pos);
        if (d >= 0 && d < DANGER_RADIUS) {
            int gap = DANGER_RADIUS - d;
            cost += DANGER_WEIGHT * gap * gap;
        }
    }
    return cost;
}

double LookaheadController::powerCost(const GameState& before, const GameState& after) const {
    int normalBefore = before.pelletsLeft - before.powerLeft;
    if (normalBefore == 0) return -EAT_REWARD;

    bool threatened = false;
    for (const Ghost& g : before.ghosts) {
        if (g.frightened || before.tick < g.releaseTick) continue;
        int d = before.table->dist(after.pac, g.pos);
        if (d >= 0 && d <= POWER_RADIUS) { threatened = true; break; }
    }
    if (threatened) return -EAT_REWARD - POWER_THREAT_PELLETS * remainWeight_;

    return POWER_SAVE * remainWeight_;
}

double LookaheadController::leafCost(const GameState& s) const {
    if (s.won()) return 0;

    double cost = remainWeight_ * s.pelletsLeft;

    bool hasNormal = s.pelletsLeft > s.powerLeft;
    int nearest = INT_MAX;
    for (int r = 0; r < s.map->rows(); r++) {
        for (int c = 0; c < s.map->cols(); c++) {
            Pos p{r, c};
            char kind = s.pellets[s.map->index(p)];
            if (kind == 0) continue;
            if (hasNormal && kind == 2) continue;
            int d = s.table->dist(s.pac, p);
            if (d >= 0 && d < nearest) nearest = d;
        }
    }
    if (nearest != INT_MAX) cost += FOOD_WEIGHT * nearest;

    if (s.frightenedTicks > 0) {
        int closest = HUNT_RADIUS;
        for (const Ghost& g : s.ghosts) {
            if (!g.frightened || s.tick < g.releaseTick) continue;
            int d = s.table->dist(s.pac, g.pos);
            if (d >= 0 && d < closest && d <= s.frightenedTicks) closest = d;
        }
        cost += HUNT_WEIGHT * (closest - HUNT_RADIUS);
    }
    return cost;
}