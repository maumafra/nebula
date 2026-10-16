#include "Event.hpp"

namespace nebula {
    namespace event {

NebulaEvent::NebulaEvent(std::string name) : name(name) { }

Event::Event() : Module(EVENT, "event") { }

NebulaEvent *Event::poll() {
    SDL_Event sdlEvent{0};
    while(SDL_PollEvent(&sdlEvent)) {
        switch (sdlEvent.type) {
            // handle other events here
            case SDL_EVENT_KEY_UP: {
                keyboard::Keyboard *keyboard = ModuleRegistry::getInstance<keyboard::Keyboard>(KEYBOARD);
                keyboard->pushKeyReleased(sdlEvent.key.scancode);
                return new NebulaEvent("keyReleased");
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                mouse::Mouse *mouse = ModuleRegistry::getInstance<mouse::Mouse>(MOUSE);
                mouse->updateButtonData(sdlEvent.button.button, sdlEvent.button.down, sdlEvent.button.clicks);
                return new NebulaEvent("mouseButton");
            }
            case SDL_EVENT_WINDOW_RESIZED: {
                window::Window *window = ModuleRegistry::getInstance<window::Window>(WINDOW);
                graphics::Graphics *graphics = ModuleRegistry::getInstance<graphics::Graphics>(GRAPHICS);
                window->onSizeChange();
                graphics->onWindowSizeChange(window->getWidth(), window->getHeight());
                return new NebulaEvent("windowResized");
            }
            case SDL_EVENT_QUIT: {
                return new NebulaEvent("quit");
            }
        }
    }
    return nullptr;
}

void Event::quit() {
    SDL_Event quitEvent;
    quitEvent.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&quitEvent);
}

} // event
} // nebula
