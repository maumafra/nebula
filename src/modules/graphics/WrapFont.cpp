#include "WrapFont.hpp"

namespace nebula {
    namespace graphics {

    int w_fontGetHeight(lua_State *L) {
        ObjectProxy *proxy = (ObjectProxy*)luaL_checkudata(L, 1, "Font");
        Font *font = (Font*)proxy->pointer;
        lua_pushinteger(L, font->getHeight());
        return 1;
    }

    int w_fontGetWidth(lua_State *L) {
        ObjectProxy *proxy = (ObjectProxy*)luaL_checkudata(L, 1, "Font");
        Font *font = (Font*)proxy->pointer;
        const char *text = luaL_checkstring(L, 2);
        lua_pushinteger(L, font->getWidth(text));
        return 1;
    }

    const luaL_Reg w_fontFuncs[] = {
        {"getHeight", w_fontGetHeight},
        {"getWidth", w_fontGetWidth},
        {0, 0}
    };

    extern "C" int nlua_graphics_font(lua_State *L) {
        WrapType wrapFont;
        wrapFont.name = "Font";
        wrapFont.funcs = w_fontFuncs;
        wrapFont.fields = nullptr;

        return registerType(L, wrapFont);
    }
} // graphics
} // nebula
