/* 0x88202CD8: with a copy of the first list entry's name, either refresh the
 * owner (fn_88202900) when the key names that first entry, or walk the list and
 * set the +0xD flag on the entry whose name equals the key. Names are
 * reference-counted strings (length at -0xC). The name stays fn_ because
 * fk_002.c and script_callback_batch_g.c call it by that name.
 * Route: ltcg, /Oc.
 * Lever: the equality helper reads both string pointers into locals before
 * comparing lengths; that keeps the target's `lwz *key` before `lwz e->name`
 * inside the loop (reading through the pointers swaps the two loads). */
#include "fam4_refstr.h"

#ifdef _MSC_VER
#define Q5S_NMO26_NL_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO26_NL_NOALIAS
#endif

typedef unsigned int q5s_nmo26_nl_u32;
typedef unsigned char q5s_nmo26_nl_u8;

typedef struct Q5sNmo26NlEnt {
    struct Q5sNmo26NlEnt *next; /* +0x0 */
    q5s_nmo26_nl_u32 pad4;
    char *name;                 /* +0x8 */
    q5s_nmo26_nl_u8 bc, bd;     /* +0xC, +0xD */
} Q5sNmo26NlEnt;
typedef struct Q5sNmo26NlList { char pad[0x14]; Q5sNmo26NlEnt *head; } Q5sNmo26NlList;
typedef struct Q5sNmo26NlOwner { char pad[0x10]; Q5sNmo26NlList *lst; } Q5sNmo26NlOwner;

extern Q5S_NMO26_NL_NOALIAS int fn_885630C0(const void *a, const void *b, int n);
extern Q5S_NMO26_NL_NOALIAS void ts4_if_get_u32_lbl_88D3E418_882016F8(char **out, void *src);
extern void fn_88202900(Q5sNmo26NlOwner *m);

static __inline int q5s_nmo26_nl_len(const char *s) { return ((const int *)s)[-3]; }

static __inline q5s_nmo26_nl_u8 q5s_nmo26_nl_eq(char *const *a, char *const *b)
{
    char *x = *a, *y = *b;
    if (q5s_nmo26_nl_len(x) != q5s_nmo26_nl_len(y))
        return 0;
    return fn_885630C0(x, y, q5s_nmo26_nl_len(x)) == 0;
}

void fn_88202CD8(Q5sNmo26NlOwner *self, char **key)
{
    char *s;
    Q5sNmo26NlEnt *e;
    ts4_if_get_u32_lbl_88D3E418_882016F8(&s, &self->lst->head->name);
    if (q5s_nmo26_nl_eq(key, &s)) {
        fn_88202900(self);
    } else {
        for (e = self->lst->head; e; e = e->next) {
            if (q5s_nmo26_nl_eq(key, &e->name)) {
                e->bd = 1;
                break;
            }
        }
    }
    ts4_str_release(s);
}
