/* 0x881B3548: fetch the native pointer behind Lua argument 1. A full userdata gives lua_touserdata(L, 1);
 * a table is indexed with the 8-character key lbl_880E38C0 (rawget on a pushed copy) and the field must be
 * a full or light userdata, else luaL_error(lbl_880E38CC); the pointer is read and the field popped.
 * Anything else raises luaL_argerror(L, 1, lbl_880E3908). Route: LTCG, /Oc, with lib3_lua_auxlib.c as
 * context (its luaL_error definition sets the 0x80 frame); the bad-field test needs a flag local to keep
 * the luaL_error call in line. */
typedef unsigned int u32;
typedef struct Q5sNmo18UdTv { int tt; u32 pad; u32 lo; u32 hi; } Q5sNmo18UdTv;
typedef struct Q5sNmo18UdL { u32 f0; u32 f4; u32 f8; Q5sNmo18UdTv *top; Q5sNmo18UdTv *base; } Q5sNmo18UdL;
#ifdef _MSC_VER
#define Q5S_NMO18_UD_NORETURN __declspec(noreturn)
#else
#define Q5S_NMO18_UD_NORETURN
#endif
extern char lbl_880E38C0[];
extern char lbl_880E38CC[];
extern char lbl_880E3908[];
extern void *lib3_lua_touserdata_88822230(Q5sNmo18UdL *L, int idx);
extern void ts4_lua_pushvalue_88824248(Q5sNmo18UdL *L, int idx);
extern void ts4_lua_pushlstring_88823FC0(Q5sNmo18UdL *L, const char *s, u32 len);
extern void ts4_lua_rawget_88823AE8(Q5sNmo18UdL *L, int idx);
extern int lib3_luaL_error_8882E5F0(Q5sNmo18UdL *L, const char *fmt);
extern void lua3_lua_settop_888246A8(Q5sNmo18UdL *L, int idx);
extern Q5S_NMO18_UD_NORETURN int lib3_luaL_argerror_8882E6B8(Q5sNmo18UdL *L, int narg, const char *extramsg);
void *ts4_lua_check_udata_881B3548(Q5sNmo18UdL *L)
{
    Q5sNmo18UdTv *o = L->base;
    if (o < L->top && o != 0) {
        int t = o->tt;
        if (t == 7) {
            return lib3_lua_touserdata_88822230(L, 1);
        }
        if (t == 5) {
            void *p;
            ts4_lua_pushvalue_88824248(L, 1);
            ts4_lua_pushlstring_88823FC0(L, lbl_880E38C0, 8);
            ts4_lua_rawget_88823AE8(L, -2);
            o = L->top - 1;
            {
                int bad = 1;
                if (o != 0 && (o->tt == 7 || o->tt == 2)) bad = 0;
                if (bad) lib3_luaL_error_8882E5F0(L, lbl_880E38CC);
            }
            p = lib3_lua_touserdata_88822230(L, -1);
            lua3_lua_settop_888246A8(L, -2);
            return p;
        }
    }
    lib3_luaL_argerror_8882E6B8(L, 1, lbl_880E3908);
#ifndef _MSC_VER
    return 0;
#endif
}
