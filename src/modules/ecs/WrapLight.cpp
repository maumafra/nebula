#include "WrapLight.hpp"

namespace nebula {
    namespace ecs {

    int w_lightIndex(lua_State *L) {
        ComponentProxy *proxy = (ComponentProxy*)luaL_checkudata(L, 1, "Light");
        Light *light = (Light*) proxy->pointer;
        const char *key = luaL_checkstring(L, 2);

        if (strcmp(key, "x") == 0) {
            lua_pushnumber(L, light->x);
        } else if (strcmp(key, "y") == 0) {
            lua_pushnumber(L, light->y);
        } else if (strcmp(key, "radius") == 0) {
            lua_pushnumber(L, light->radius);
        } else if (strcmp(key, "enabled") == 0) {
            lua_pushboolean(L, light->enabled);
        } else if (strcmp(key, "height") == 0) {
            lua_pushnumber(L, light->height);
        } else if (strcmp(key, "intensity") == 0) {
            lua_pushnumber(L, light->intensity);
        } else if (strcmp(key, "tostring") == 0) {
            lua_pushstring(L, proxy->name);
            lua_pushcclosure(L, w_tostring, 1);
        } else {
            lua_pushnil(L);
        }

        return 1;
    }

    int w_lightNewIndex(lua_State *L) {
        ComponentProxy *proxy = (ComponentProxy*)luaL_checkudata(L, 1, "Light");
        Light *light = (Light*) proxy->pointer;
        const char *key = luaL_checkstring(L, 2);

        if (strcmp(key, "x") == 0) {
            light->x = (float)luaL_checknumber(L, 3);
        } else if (strcmp(key, "y") == 0) {
            light->y = (float)luaL_checknumber(L, 3);
        } else if (strcmp(key, "radius") == 0) {
            light->radius = (float)luaL_checknumber(L, 3);
        } else if (strcmp(key, "enabled") == 0) {
            light->enabled = lua_toboolean(L, 3);
        } else if (strcmp(key, "height") == 0) {
            light->height = (float)luaL_checknumber(L, 3);
        } else if (strcmp(key, "intensity") == 0) {
            light->intensity = (float)luaL_checknumber(L, 3);
        } else {
            luaL_error(L, "Invalid field: Light.%s", key);
        }

        return 0;
    }

    static int w_lightToString(lua_State* L) {
        ComponentProxy *proxy = (ComponentProxy*)luaL_checkudata(L, 1, "Light");
        Light *light = (Light*) proxy->pointer;
        lua_pushfstring(L, "Light(%f, %f, %f)", light->radius, light->intensity, light->height);
        return 1;
    }

    static int w_compName(lua_State *L) {
        lua_pushstring(L, "Light");
        return 1;
    }

    static int w_compId(lua_State *L) {
        lua_pushinteger(L, ComponentIds::LIGHT_ID);
        return 1;
    }

    const luaL_Reg w_lightFuncs[] = {
        {"__index", w_lightIndex},
        {"__newindex", w_lightNewIndex},
        {0, 0}
    };

    const luaL_Reg w_lightFields[] = {
        {"__compName", w_compName},
        {"__compId", w_compId},
        {0, 0}
    };

    extern "C" int nlua_ecs_light(lua_State *L) {
        WrapType wrapLight;
        wrapLight.name = "Light";
        wrapLight.funcs = w_lightFuncs;
        wrapLight.fields = w_lightFields;

        return registerComponent(L, wrapLight);
    }
} // ecs
} // nebula
