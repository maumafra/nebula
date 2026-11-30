#include "WrapTexture.hpp"

namespace nebula {
    namespace graphics {

    int w_textureGetWidth(lua_State *L) {
        ObjectProxy *proxy = (ObjectProxy*)luaL_checkudata(L, 1, "Texture");
        Texture *texture = (Texture*)proxy->pointer;
        lua_pushinteger(L, texture->width);
        return 1;
    }

    int w_textureGetHeight(lua_State *L) {
        ObjectProxy *proxy = (ObjectProxy*)luaL_checkudata(L, 1, "Texture");
        Texture *texture = (Texture*)proxy->pointer;
        lua_pushinteger(L, texture->height);
        return 1;
    }

    int w_textureGetId(lua_State *L) {
        ObjectProxy *proxy = (ObjectProxy*)luaL_checkudata(L, 1, "Texture");
        Texture *texture = (Texture*)proxy->pointer;
        lua_pushinteger(L, texture->getId());
        return 1;
    }

    const luaL_Reg w_textureFuncs[] = {
        {"getWidth", w_textureGetWidth},
        {"getHeight", w_textureGetHeight},
        {"getId", w_textureGetId},
        {0, 0}
    };

    extern "C" int nlua_graphics_texture(lua_State *L) {
        WrapType wrapTexture;
        wrapTexture.name = "Texture";
        wrapTexture.funcs = w_textureFuncs;
        wrapTexture.fields = nullptr;

        return registerType(L, wrapTexture);
    }
} // graphics
} // nebula
