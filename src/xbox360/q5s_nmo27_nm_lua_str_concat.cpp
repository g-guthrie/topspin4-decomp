/* 0x887AB820: Lua binding registered by lg1_name_table_build.c:
 * n = lua_gettop; s1 = empty string, filled from argument 1 by
 * fn_887A33A8(&args[1], &s1, 0); s2 = empty string, filled by
 * fn_887A3560(&s1, n, args, &s2); push s2; release both; return 1.
 * Route: ltcg, /Oc. Name stays fn_ (lg1_name_table_build.c takes its address).
 * Lever: C++ string class with __forceinline ctor (manager-or-create, then
 * the shared empty string) and dtor (release). The same body in C with block
 * locals swaps r30/r31 (manager base vs args pointer, 6 off); the first ctor
 * needs the `if (m) q = m; else q = create();` arm order. */
extern "C" {
#include "fam4_refstr.h"
}
typedef unsigned int q5s_nmo27_ls_u32;
#ifdef _MSC_VER
#define Q5S_NMO27_LS_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO27_LS_NOALIAS
#define __forceinline inline
#endif
struct Q5sNmo27LsTv { q5s_nmo27_ls_u32 w[4]; };
struct Q5sNmo27LsSt { q5s_nmo27_ls_u32 pad[3]; Q5sNmo27LsTv *top; Q5sNmo27LsTv *base; };
struct Q5sNmo27LsL { Q5sNmo27LsSt *st; };
struct Q5sNmo27LsMgr;
struct Q5sNmo27LsMgrVt { void *s0, *s1, *s2, *s3; char *(*get_nil)(Q5sNmo27LsMgr *m); };
struct Q5sNmo27LsMgr { Q5sNmo27LsMgrVt *vt; };
struct Q5sNmo27LsRes { void *a, *b; };
extern "C" Q5sNmo27LsMgr *lbl_88D3E414;
extern "C" Q5sNmo27LsMgr *fn_8819A9D8(void);
struct Q5sNmo27LsStr {
    char *p;
    __forceinline Q5sNmo27LsStr() { Q5sNmo27LsMgr *m = lbl_88D3E414; Q5sNmo27LsMgr *q; if (m) q = m; else q = fn_8819A9D8(); p = q->vt->get_nil(q) + 0x10; }
    __forceinline ~Q5sNmo27LsStr() { ts4_str_release(p); }
};
extern "C" Q5S_NMO27_LS_NOALIAS void fn_887A33A8(void *arg, Q5sNmo27LsStr *out, int z);
extern "C" Q5S_NMO27_LS_NOALIAS void fn_887A3560(Q5sNmo27LsStr *in, int n, void *a, Q5sNmo27LsStr *out);
extern "C" Q5S_NMO27_LS_NOALIAS void ts4_lua_push_wstring_881B1BF8(Q5sNmo27LsRes *out, void *L, const char *s);

extern "C" int fn_887AB820(Q5sNmo27LsL *L, char *a)
{
    int n = (int)(L->st->top - L->st->base);
    Q5sNmo27LsStr s1;
    fn_887A33A8(a + 8, &s1, 0);
    Q5sNmo27LsStr s2;
    fn_887A3560(&s1, n, a, &s2);
    {
        char *p = s2.p;
        Q5sNmo27LsRes r;
        ts4_lua_push_wstring_881B1BF8(&r, L, p);
    }
    return 1;
}
