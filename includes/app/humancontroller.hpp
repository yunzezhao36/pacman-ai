#ifndef APP_HUMANCONTROLLER_HPP
#define APP_HUMANCONTROLLER_HPP

#include "ai/controller.hpp"

class HumanController : public Controller {
public:
    void update() override;
    void reset() override;
    Dir decide(const GameState& state) override;

private:
    Dir wanted_ = Dir::NONE;
};

#endif