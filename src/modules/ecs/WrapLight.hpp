#pragma once

#include "../common/WrapType.hpp"
#include "../common/LuaBidings.hpp"
#include "Components.hpp"

#include <cstring>

namespace nebula {
    namespace ecs {
    
    static int lightConstructor(lua_State *L, const bool emptyConstructor) {
        Light *light = new Light();
        ComponentProxy *proxy = (ComponentProxy*)lua_newuserdata(L, sizeof(ComponentProxy));
        proxy->name = "Light";
        proxy->pointer = light;
        light->x = 0.0f;
        light->y = 0.0f;
        light->radius = 0.0f;
        light->enabled = true;
        light->height = 1.0f;
        light->intensity = 0.0f;
        if (!emptyConstructor) {
            lua_pushnil(L); // first key
            while (lua_next(L, 2) != 0) {
                const char *keyName = lua_tostring(L, -2);

                if (strcmp(keyName, "x") == 0) {
                    light->x = (float)luaL_checknumber(L, -1);
                } else if (strcmp(keyName, "y") == 0) {
                    light->y = (float)luaL_checknumber(L, -1);
                } else if (strcmp(keyName, "radius") == 0) {
                    light->radius = (float)luaL_checknumber(L, -1);
                } else if (strcmp(keyName, "enabled") == 0) {
                    if (lua_isboolean(L, -1)) {
                        luaL_error(L, "Invalid field: Light.%s should be boolean.", keyName);
                    }
                    light->enabled = (bool)lua_toboolean(L, -1);
                } else if (strcmp(keyName, "height") == 0) {
                    light->height = (float)luaL_checknumber(L, -1);
                } else if (strcmp(keyName, "intensity") == 0) {
                    light->intensity = (float)luaL_checknumber(L, -1);
                } else {
                    luaL_error(L, "Invalid field: Light.%s", keyName);
                }

                lua_pop(L, 1); // pops value
            }
        }
        luaL_getmetatable(L, "Light");
        lua_setmetatable(L, -2);

        return 1;
    };

    extern "C" int nlua_ecs_light(lua_State *L);
} // ecs
} // nebula
