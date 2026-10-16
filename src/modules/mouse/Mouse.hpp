#pragma once

#include "../common/Module.hpp"
#include "../window/Window.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <string>
#include <unordered_map>

// SDL goes for 5 mouse buttons
#define MOUSE_BUTTONS_COUNT 5

namespace nebula {
    namespace mouse {

class Mouse : public Module {
public:
    Mouse();

    void getPosition(float &x, float &y) const;

    void setPosition(float x, float y);

    bool isPressed(const std::string &button) const;

    bool isReleased(const std::string &button) const;

    bool isGrabbed() const;

    void setGrabbed(const bool grabbed);

    void updateButtonData(uint8_t button, bool down, uint8_t clicks);

    bool isClicked(const std::string &button);

    int getClicks(const std::string &buttonName);

    void resetButtonsState();

private:
    bool buttonState[MOUSE_BUTTONS_COUNT];
    bool prevFrameButtonState[MOUSE_BUTTONS_COUNT];
    uint8_t buttonClicks[MOUSE_BUTTONS_COUNT];
};

} // mouse
} // nebula
