/* Derived from Lua 5.0.2 (MIT license, Copyright (C) 1994-2004 Tecgraf, PUC-Rio); see THIRD_PARTY_NOTICES.md. */
/* ldump.c DumpConstants (Swing_DLL.xex 0x8881CCE8): LuaPlus adds a wide-string constant case.
   Lever (nmo37): both element addresses are written `p = f->k; p += i;` (and the same for f->p), which gives
   the index-first add/lwzx (r30 + base) of the original; `&f->k[i]` / `f->p[i]` put the base first. /Oc. */
#include "lua2.h"


typedef int (*q5s_nmo37_Chunkwriter)(lua_State *L, const void *p, u32 sz, void *ud);
typedef struct Q5sNmo37DumpState {
    lua_State *L;
    q5s_nmo37_Chunkwriter write;
    void *data;
    int swap;
    char endian;
    Mbuffer b;
} Q5sNmo37DumpState;

extern void lua2_DumpBlock_8881C828(const void *b, u32 size, Q5sNmo37DumpState *D);
extern void lua2_DumpWString_8881CBF0(TString *s, Q5sNmo37DumpState *D);
extern void lua2_DumpString_8881CC68(TString *s, Q5sNmo37DumpState *D);
extern void lua2_DumpFunction_8881CFA8(const Proto *f, const TString *p, Q5sNmo37DumpState *D);

#define DumpByte(y, D) \
    { \
        char x_ = (char)(y); \
        lua2_DumpBlock_8881C828(&x_, sizeof(x_), D); \
    }
#define DumpInt(y, D) \
    { \
        int x_ = (y); \
        lua2_DumpBlock_8881C828(&x_, sizeof(x_), D); \
    }

LUA2_FORCEINLINE void q5s_nmo37_DumpNumber(double x, Q5sNmo37DumpState *D)
{
    lua2_DumpBlock_8881C828(&x, sizeof(x), D);
}

void lua2_DumpConstants_8881CCE8(const Proto *f, Q5sNmo37DumpState *D)
{
    int i, n;
    DumpInt(n = f->sizek, D);
    for (i = 0; i < n; i++) {
        const TValue *o = f->k;
        o += i;
        DumpByte(ttype(o), D);
        switch (ttype(o)) {
        case LUA2_TNUMBER: q5s_nmo37_DumpNumber(nvalue(o), D); break;
        case LUA2_TSTRING: lua2_DumpString_8881CC68(tsvalue(o), D); break;
        case LUA2_TWSTRING: lua2_DumpWString_8881CBF0(tsvalue(o), D); break;
        case LUA2_TNIL: break;
        }
    }
    DumpInt(n = f->sizep, D);
    for (i = 0; i < n; i++) {
        Proto **p = f->p;
        p += i;
        lua2_DumpFunction_8881CFA8(*p, f->source, D);
    }
}
