#ifndef SCREENS_MENUSCREEN_HPP
#define SCREENS_MENUSCREEN_HPP

#include "app/screen.hpp"

class App;

class MenuScreen : public Screen {
public:
    explicit MenuScreen(App& app);
    void update(float dt) override;
    void draw() override;

private:
    App& app;
};

#endif