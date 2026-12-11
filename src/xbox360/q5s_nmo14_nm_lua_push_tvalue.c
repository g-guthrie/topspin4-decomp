/* 0x888374C8: push a reference-counted copy of *o onto the Lua stack
 * (setobj into L->top, grow through lua_checkstack(L, 1) when the call
 * frame is full, then bump top). Route: LTCG, /Oc, no context. */
#include "d3d_lua.h"

extern int lib3_lua_checkstack_88822028(Ts4LuaState *L, int size);

void ts4_lua_push_tvalue_888374C8(Ts4LuaState *L, Ts4LuaValue *o)
{
    TS4_SETOBJ(L, L->top, o);
    if (L->top >= L->ci->top)
        lib3_lua_checkstack_88822028(L, 1);
    L->top++;
}
