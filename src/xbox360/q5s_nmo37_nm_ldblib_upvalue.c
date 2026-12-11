/* q5s_nmo37_nm_ldblib_upvalue.c - Lua 5.0.2 (LuaPlus) lapi.c: lua_setupvalue / lua_getupvalue as LTCG
 * specialised them for ldblib's auxupvalue: funcindex 1 is folded into aux_upvalue
 * (ts4_if_get_u32_off10_88822128), so both take (L, n).
 * Swing_DLL.xex 0x88822AC8 (0xec), 0x88822BB8 (0xe8). Route ltcg, /Oc.
 * Lever BB: the typed aux_upvalue must be in the link as flags(/Ob1) context
 * (q5s_nmo37_nm_ctx_aux_upvalue.c); with it opaque, or with fk2_006.c's word-typed copy, the val
 * load is scheduled early (14 off / 49 off).
 */
#include "lua2.h"
extern const char *ts4_if_get_u32_off10_88822128(lua_State *L, int n, TValue **val); /* aux_upvalue(L, L->base, n, val) */

const char *lua2_lua_setupvalue_88822AC8(lua_State *L, int n)
{
    TValue *val;
    const char *name = ts4_if_get_u32_off10_88822128(L, n, &val);
    if (name) {
        L->top--;
        setobj(L, val, L->top);
        setnilvalue(L, L->top);
    }
    return name;
}

const char *lua2_lua_getupvalue_88822BB8(lua_State *L, int n)
{
    TValue *val;
    const char *name = ts4_if_get_u32_off10_88822128(L, n, &val);
    if (name) {
        setobj(L, L->top, val);
        if (L->top >= L->ci->top) {
            if ((char *)L->stack_last - (char *)L->top <= 16) {
                if (1 <= L->stacksize)
                    lua2_luaD_reallocstack_8881D478(L, 2 * L->stacksize);
                else
                    lua2_luaD_reallocstack_8881D478(L, L->stacksize + 1 + 5);
            }
        }
        L->top++;
    }
    return name;
}
