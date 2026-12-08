#include "ai/controller.hpp"

Controller::~Controller() = default;
void Controller::update() {}
void Controller::reset() {}
const AIDebugInfo* Controller::debug() const { return nullptr; }