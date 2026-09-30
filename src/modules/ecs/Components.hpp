#pragma once

#include <string>

#include "Definitions.hpp"

#include "../graphics/Texture.h"
#include "../graphics/Font.hpp"

struct Position {
    float x, y;
};

struct Scale {
    float x, y;
};

struct Quad {
    float width, height;
};

struct Sprite {
    nebula::graphics::Texture* texture;
};

struct Text {
    nebula::graphics::Font *font;
    std::string value {};
};

struct Color {
    float r, g, b, a;
};

struct Rotation {
    float value;
};

struct CollisionBox {
    float width, height;
    float x, y;
};

// lua proxy for components
//struct ComponentProxy {
//    void *pointer;
//};

struct ComponentProxy {
    nebula::ecs::EntityId entity;
    nebula::ecs::ComponentId id;
    const char *name;
    void *pointer;
};

//template <typename T>
//T* ensureProxyComponent(ComponentProxy *proxy) {
//    if (proxy == nullptr) {
//        return nullptr;
//    }
//}