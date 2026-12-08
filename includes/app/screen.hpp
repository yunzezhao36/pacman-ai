#ifndef APP_SCREEN_HPP
#define APP_SCREEN_HPP

class Screen {
public:
    virtual ~Screen() = default;
    virtual void update(float dt) = 0;
    virtual void draw() = 0;
};

#endif