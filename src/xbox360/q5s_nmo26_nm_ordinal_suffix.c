/* 0x887A1168: append the localized ordinal suffix to a wide reference-counted
 * string: hash the last digit(s) (ts4_if_get_u32_off0_88779BB0 maps 1/2/3/teens
 * to string ids), look the id up in the text table lbl_88D41FC4 (when loaded)
 * into an empty string and append the result. The name stays fn_ because
 * q5s_nmo25_nm_lua_nilstr.c calls it by that name.
 * Route: ltcg, /Oc, with the hash callee's source as /Ob0 context
 * (fam5_nm_000.c): LTCG knows the leaf callee's register use, which gives the
 * target's `mr r4,r3` before `mr r30,r3`. The result string is read once
 * through a volatile view (`*(char *volatile *)&o.p`) so it loads straight
 * into r31 after the bool test. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo26_os_u32;

typedef struct Q5sNmo26OsTable {
    char pad[0xf0];
    void *loaded; /* +0xF0 */
} Q5sNmo26OsTable;

/* Out string slot: one handle plus padding (an 8-byte stack slot). */
typedef struct Q5sNmo26OsStr {
    char *p;
    q5s_nmo26_os_u32 pad;
} Q5sNmo26OsStr;

extern Q5sNmo26OsTable *lbl_88D41FC4;
extern void ts4_if_get_u32_off0_88779BB0(q5s_nmo26_os_u32 *out, char **in);
extern Q5sNmo26OsStr *ts4_mgr_get_ref_881AA7A0(Q5sNmo26OsStr *out);
extern unsigned char fn_881EC6D8(Q5sNmo26OsTable *t, q5s_nmo26_os_u32 *id, Q5sNmo26OsStr *out);
extern void ts4_wstr_append_n_8819C210(char **s, const char *p, int n);

void fn_887A1168(char **s)
{
    q5s_nmo26_os_u32 id;
    Q5sNmo26OsStr o;
    unsigned char ok;
    Q5sNmo26OsTable *t;
    ts4_if_get_u32_off0_88779BB0(&id, s);
    ts4_mgr_get_ref_881AA7A0(&o);
    t = lbl_88D41FC4;
    if (t->loaded)
        ok = fn_881EC6D8(t, &id, &o);
    else
        ok = 0;
    {
        char *p = *(char *volatile *)&o.p;
        if (ok)
            ts4_wstr_append_n_8819C210(s, p, TS4_STR_REP(p)->length);
        ts4_str_release(p);
    }
}
