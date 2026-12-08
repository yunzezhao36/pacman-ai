#ifndef AI_CONTROLLER_HPP
#define AI_CONTROLLER_HPP

#include "core/gamestate.hpp"

struct AIDebugInfo {
    Pos origin;
    double dirCost[4] = {0, 0, 0, 0};
    bool dirValid[4] = {false, false, false, false};
    long nodes = 0;
    double ms = 0;
};

class Controller {
public:
    virtual ~Controller();
    virtual void update();
    virtual void reset();
    virtual Dir decide(const GameState& state) = 0;
    virtual const AIDebugInfo* debug() const;
};

#endif