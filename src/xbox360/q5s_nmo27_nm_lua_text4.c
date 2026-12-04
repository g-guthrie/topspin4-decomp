/* 0x887AB200: Lua binding registered by lg1_name_table_build.c: reads
 * int args 1..3 and a boolean arg 4, has fn_887A3F38 (RUI manager
 * lbl_88D45A60) fill a string, converts its first word through
 * ts4_string_from_wide_default_owner_8819AC38, pushes the result and
 * returns 1. Arguments are evaluated right to left.
 * Route: ltcg, /Oc. Name stays fn_ (lg1_name_table_build.c takes its address).
 * Same family as q5s_nmo25_nm_lua_nilstr.c (noalias string writers). */
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_la_u32;
#ifdef _MSC_VER
#define Q5S_NMO27_LA_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO27_LA_NOALIAS
#endif
typedef struct Q5sNmo27LaArgs {
    q5s_nmo27_la_u32 pad0, pad4;
    void **l8; int ic;
    void **l10; int i14;
    void **l18; int i1c;
    void **l20; int i24;
} Q5sNmo27LaArgs;
typedef struct Q5sNmo27LaRes { void *a, *b; } Q5sNmo27LaRes;
extern void *lbl_88D45A60;
extern double ts4_lua_tonumber_88822420(void *L, int idx);
extern int ts4_lua_toboolean_88822398(void *L, int idx);
extern char **fn_887A3F38(char **out, void *g, int a, int b, int c, int d);
extern Q5S_NMO27_LA_NOALIAS void ts4_string_from_wide_default_owner_8819AC38(char **out, char *s);
extern Q5S_NMO27_LA_NOALIAS void ts4_lua_push_wstring_881B1BF8(Q5sNmo27LaRes *out, void *L, const char *s);

int fn_887AB200(void *L, Q5sNmo27LaArgs *a)
{
    int b = ts4_lua_toboolean_88822398(*a->l20, a->i24) != 0;
    int x4 = (int)ts4_lua_tonumber_88822420(*a->l18, a->i1c);
    int x3 = (int)ts4_lua_tonumber_88822420(*a->l10, a->i14);
    int x2 = (int)ts4_lua_tonumber_88822420(*a->l8, a->ic);
    char *s;
    Q5sNmo27LaRes r;
    {
        char *t;
        ts4_string_from_wide_default_owner_8819AC38(&s, *fn_887A3F38(&t, lbl_88D45A60, x2, x3, x4, b));
        ts4_str_release(t);
    }
    {
        char *p = s;
        ts4_lua_push_wstring_881B1BF8(&r, L, p);
        ts4_str_release(p);
    }
    return 1;
}
