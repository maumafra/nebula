#pragma once

#include <string>

#include "Definitions.hpp"

#include "../graphics/Texture.h"
#include "../graphics/Font.hpp"

enum ComponentIds {
    UNDEFINED_ID = 0,
    POSITION_ID = 1,
    SCALE_ID = 2,
    QUAD_ID = 3,
    SPRITE_ID = 4,
    TEXT_ID = 5,
    COLOR_ID = 6,
    ROTATION_ID = 7,
    COLLISION_BOX_ID = 8,
    LIGHT_ID = 9,
    ComponentIds_COUNT = 10
};

enum ColorUsage {
    TEXTURE,
    LIGHT,
    RAW,
    ALL
};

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
    nebula::graphics::Texture* normal;
};

struct Text {
    nebula::graphics::Font *font;
    std::string value {};
};

struct Color {
    float r, g, b, a = 1.0f;
    ColorUsage usage = ColorUsage::ALL;
};

struct Rotation {
    float value;
};

struct CollisionBox {
    float width, height;
    float x, y;
};

struct Light {
    float intensity;
    float radius;
    float height;
    float x, y;
    bool enabled = true;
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