#ifndef AI_LOOKAHEADCONTROLLER_HPP
#define AI_LOOKAHEADCONTROLLER_HPP

#include <random>
#include <vector>
#include "ai/controller.hpp"

class LookaheadController : public Controller {
public:
    explicit LookaheadController(int depth);
    void setDepth(int depth);
    int depth() const;
    Dir decide(const GameState& state) override;
    const AIDebugInfo* debug() const override;

    // changable
    static constexpr double GAMMA = 0.9;
    static constexpr double DEATH_COST = 10e6;
    static constexpr double WIN_BONUS = 100.0;
    static constexpr double REVERSE_PENALTY = 0.1;

    static constexpr double EAT_REWARD = 1.0;
    static constexpr double FOOD_WEIGHT = 0.5;

    static constexpr int    DANGER_RADIUS = 4;
    static constexpr double DANGER_WEIGHT = 2.0;

    static constexpr int    POWER_RADIUS         = 6;
    static constexpr double POWER_THREAT_PELLETS = 0.3;   
    static constexpr double POWER_SAVE           = 0.6;   

    static constexpr int    HUNT_RADIUS = 8;
    static constexpr double HUNT_WEIGHT = 1.5;

private:
    double search(const GameState& state, int depth);
    double stepCost(const GameState& before, const GameState& after) const;
    double powerCost(const GameState& before, const GameState& after) const;
    double leafCost(const GameState& state) const;
    std::vector<Dir> legalMoves(const GameState& state) const;

    int depth_;
    long nodes_ = 0;
    double remainWeight_ = 0;
    AIDebugInfo info_;
    std::mt19937 rng_;
};

#endif