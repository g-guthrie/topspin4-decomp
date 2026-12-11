/* q5s_nmo37_nm_lstate.c - Lua 5.0.2 (LuaPlus) lstate.c: luaE_newthread.
 * Swing_DLL.xex 0x88813970 (0xf4). Route ltcg, /Oc, no context.
 * Lever N: the nCcalls store goes through a u16 pointer so it lands in the
 * target's schedule slot inside preinit_state.
 */
#include "lua2.h"
extern lua_State *ts4_if_get_u32_off14_88813840(lua_State *L); /* mallocstate */
extern void lua2_stack_init_88813638(lua_State *L1, lua_State *L);

LUA2_FORCEINLINE void q5s_nmo37_link(lua_State *L, GCheader *o, lu_byte tt)
{
    o->prev = (GCheader *)&G(L)->rootgc;
    o->next = G(L)->rootgc;
    G(L)->rootgc = o;
    if (o->next) o->next->prev = o;
    o->marked = 0;
    o->tt = tt;
}

LUA2_FORCEINLINE void q5s_nmo37_preinit(lua_State *L)
{
    L->stack = 0;
    L->stacksize = 0;
    L->errorJmp = 0;
    L->hook = 0;
    L->hookmask = L->hookinit = 0;
    L->basehookcount = 0;
    L->allowhook = 1;
    L->hookcount = L->basehookcount;
    L->openupval = 0;
    L->size_ci = 0;
    { u16 *p_ = &L->nCcalls; *p_ = 0; }
    L->base_ci = L->ci = 0;
    L->errfunc = 0;
    L->stateUserData = 0;
    L->_gt.tt = LUA2_TNIL;
    L->_gt.value.p = 0;
}

lua_State *lua2_luaE_newthread_88813970(lua_State *L)
{
    lua_State *L1 = ts4_if_get_u32_off14_88813840(L);
    q5s_nmo37_link(L, &L1->h, LUA2_TTHREAD);
    q5s_nmo37_preinit(L1);
    L1->l_G = L->l_G;
    lua2_stack_init_88813638(L1, L);
    {
        TValue *o1 = &L1->_gt;
        const TValue *o2 = &L->_gt;
        o1->tt = o2->tt;
        o1->value = o2->value;
        LUA2_ADDREF(o1);
    }
    return L1;
}
