/* Lua bindings registered by lg1_name_table_build.c (through
 * ts4_lua_call_thunk_881B1860): each reads numeric/boolean Lua arguments,
 * has a game-side lookup fill a reference-counted string, pushes the result
 * and returns 1. The names stay fn_ because lg1_name_table_build.c takes
 * their addresses by those names.
 * Route: ltcg, /Oc.
 * Lever: the callee that receives the string slot's address is declared
 * __declspec(noalias) (fn_8879D148 / fn_8879D4E0 / fn_887A1168, and the
 * push / loop-call result writers). Without it MSVC keeps the slot store
 * after the next argument loads (2..10 instructions off); with it the slot
 * store, `lwz r9,8(a)` and the reuse of the 0x58 double-convert slot for the
 * push result all match. The string temporaries are plain (not volatile). */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_ln_u32;

#ifdef _MSC_VER
#define Q5S_NMO25_LN_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO25_LN_NOALIAS
#endif

typedef struct Q5sNmo25LnMgr Q5sNmo25LnMgr;
typedef struct Q5sNmo25LnMgrVt {
    void *slot0, *slot1, *slot2, *slot3;
    char *(*get_nil)(Q5sNmo25LnMgr *m);   /* +0x10: shared empty string header */
} Q5sNmo25LnMgrVt;
struct Q5sNmo25LnMgr { Q5sNmo25LnMgrVt *vt; };

/* Argument block handed over by the Lua call thunk: (state, index) pairs. */
typedef struct Q5sNmo25LnArgs {
    q5s_nmo25_ln_u32 pad0, pad4;
    void **l8; int ic;     /* argument 1 */
    void **l10; int i14;   /* argument 2 */
} Q5sNmo25LnArgs;

typedef struct Q5sNmo25LnRes { void *a, *b; } Q5sNmo25LnRes;

extern Q5sNmo25LnMgr *lbl_88D3E414;
extern Q5sNmo25LnMgr *fn_8819A9D8(void);
extern void *lbl_88D45A60;
extern double ts4_lua_tonumber_88822420(void *L, int idx);
extern int ts4_lua_toboolean_88822398(void *L, int idx);
extern Q5S_NMO25_LN_NOALIAS void fn_8879D148(void *g, char **out, float f, int x);
extern Q5S_NMO25_LN_NOALIAS void fn_8879D4E0(void *g, char **out, int x);
extern q5s_nmo25_ln_u32 *fn_8879D798(char **out, void *g, int x, int b);
extern Q5S_NMO25_LN_NOALIAS void fn_887A1168(char **s);
extern Q5S_NMO25_LN_NOALIAS void ts4_lua_push_wstring_881B1BF8(Q5sNmo25LnRes *out, void *L, const char *s);
extern Q5S_NMO25_LN_NOALIAS void ts4_loop_call_seq_u32_off0_881B1B68(Q5sNmo25LnRes *out, void *L, q5s_nmo25_ln_u32 v);

/* 0x887AB3C8: s = lookup(float arg1, int arg2); push s. */
int fn_887AB3C8(void *L, Q5sNmo25LnArgs *a)
{
    Q5sNmo25LnMgr *m = lbl_88D3E414;
    char *s; int x; float f; Q5sNmo25LnRes r;
    if (!m) m = fn_8819A9D8();
    s = m->vt->get_nil(m) + 0x10;
    x = (int)ts4_lua_tonumber_88822420(*a->l10, a->i14);
    f = (float)ts4_lua_tonumber_88822420(*a->l8, a->ic);
    fn_8879D148(lbl_88D45A60, &s, f, x);
    {
        char *p = s;
        ts4_lua_push_wstring_881B1BF8(&r, L, p);
        ts4_str_release(p);
    }
    return 1;
}

/* 0x887AB4B0: s = lookup(int arg1); post-process s; push s. */
int fn_887AB4B0(void *L, Q5sNmo25LnArgs *a)
{
    Q5sNmo25LnMgr *m = lbl_88D3E414;
    char *s; int x; Q5sNmo25LnRes r;
    if (!m) m = fn_8819A9D8();
    s = m->vt->get_nil(m) + 0x10;
    x = (int)ts4_lua_tonumber_88822420(*a->l8, a->ic);
    fn_8879D4E0(lbl_88D45A60, &s, x);
    fn_887A1168(&s);
    {
        char *p = s;
        ts4_lua_push_wstring_881B1BF8(&r, L, p);
        ts4_str_release(p);
    }
    return 1;
}

/* 0x887AB5A0: s = lookup(int arg1); push s. */
int fn_887AB5A0(void *L, Q5sNmo25LnArgs *a)
{
    Q5sNmo25LnMgr *m = lbl_88D3E414;
    char *s; int x; Q5sNmo25LnRes r;
    if (!m) m = fn_8819A9D8();
    s = m->vt->get_nil(m) + 0x10;
    x = (int)ts4_lua_tonumber_88822420(*a->l8, a->ic);
    fn_8879D4E0(lbl_88D45A60, &s, x);
    {
        char *p = s;
        ts4_lua_push_wstring_881B1BF8(&r, L, p);
        ts4_str_release(p);
    }
    return 1;
}

/* 0x887AB688: v = first word of lookup(int arg1, bool arg2); push v. */
int fn_887AB688(void *L, Q5sNmo25LnArgs *a)
{
    int b = ts4_lua_toboolean_88822398(*a->l10, a->i14) != 0;
    int x = (int)ts4_lua_tonumber_88822420(*a->l8, a->ic);
    q5s_nmo25_ln_u32 v;
    Q5sNmo25LnRes r;
    {
        char *t;
        v = *fn_8879D798(&t, lbl_88D45A60, x, b);
        ts4_str_release(t);
    }
    ts4_loop_call_seq_u32_off0_881B1B68(&r, L, v);
    return 1;
}
