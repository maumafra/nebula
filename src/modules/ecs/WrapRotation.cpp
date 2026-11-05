#include "WrapRotation.hpp"

namespace nebula {
    namespace ecs {

    int w_rotationIndex(lua_State *L) {
        ComponentProxy *proxy = (ComponentProxy*)luaL_checkudata(L, 1, "Rotation");
        Rotation *rotation = (Rotation*) proxy->pointer;
        const char *key = luaL_checkstring(L, 2);

        if (strcmp(key, "value") == 0) {
            lua_pushnumber(L, rotation->value);
        } else if (strcmp(key, "tostring") == 0) {
            lua_pushstring(L, proxy->name);
            lua_pushcclosure(L, w_tostring, 1);
        } else {
            lua_pushnil(L);
        }

        return 1;
    }

    int w_rotationNewIndex(lua_State *L) {
        ComponentProxy *proxy = (ComponentProxy*)luaL_checkudata(L, 1, "Rotation");
        Rotation *rotation = (Rotation*) proxy->pointer;
        const char *key = luaL_checkstring(L, 2);

        if (strcmp(key, "value") == 0) {
            rotation->value = (float)luaL_checknumber(L, 3);
        } else {
            luaL_error(L, "Invalid field: Rotation.%s", key);
        }

        return 0;
    }

    static int w_compName(lua_State *L) {
        lua_pushstring(L, "Rotation");
        return 1;
    }

    static int w_compId(lua_State *L) {
        lua_pushinteger(L, ComponentIds::ROTATION_ID);
        return 1;
    }

    const luaL_Reg w_rotationFuncs[] = {
        {"__index", w_rotationIndex},
        {"__newindex", w_rotationNewIndex},
        {0, 0}
    };

    const luaL_Reg w_rotationFields[] = {
        {"__compName", w_compName},
        {"__compId", w_compId},
        {0, 0}
    };

    extern "C" int nlua_ecs_rotation(lua_State *L) {
        WrapType wrapRotation;
        wrapRotation.name = "Rotation";
        wrapRotation.funcs = w_rotationFuncs;
        wrapRotation.fields = w_rotationFields;

        return registerComponent(L, wrapRotation);
    }
} // ecs
} // nebula
