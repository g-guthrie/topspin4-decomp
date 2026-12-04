/* Q5S nmo37: LTCG context only (not a matched function). A typed aux_upvalue (Lua 5.0.2 ldebug/lapi) so the
   code generator sees its real prototype and body when it compiles lua_getupvalue/lua_setupvalue; the asm2c
   word-typed definition in fk2_006.c does not give that. Swing_DLL.xex 0x88822128 (already matched by
   fk2_006.c); this body also matches it (0x8c, ltcg, /Oc). funcindex 1 is folded in: fi = L->base. */
#include "lua2.h"
extern char lbl_880C1320[]; /* "" */

const char *ts4_if_get_u32_off10_88822128(lua_State *L, int n, TValue **val)
{
    StkId fi = L->base;
    Closure *f;
    if (fi->tt != LUA2_TFUNCTION) return 0;
    f = clvalue(fi);
    if (f->c.isC) {
        if (n > f->c.nupvalues) return 0;
        *val = &f->c.upvalue[n - 1];
        return lbl_880C1320;
    } else {
        Proto *p = f->l.p;
        const char *name;
        if (n > p->sizeupvalues) return 0;
        name = getstr(p->upvalues[n - 1]);
        *val = f->l.upvals[n - 1]->v;
        return name;
    }
}
