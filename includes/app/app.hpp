#ifndef APP_APP_HPP
#define APP_APP_HPP

#include <memory>
#include "app/screen.hpp"

class App {
public:
    static constexpr int W = 1280, H = 800;
    static constexpr int SIDEBAR_X = 980; 

    void run();
    void changeScreen(std::unique_ptr<Screen> next) { pending = std::move(next); }
    void quit() { running = false; }

private:
    std::unique_ptr<Screen> current;
    std::unique_ptr<Screen> pending;
    bool running = true;
};

#endif