/* 0x882091F8: looks up the component named lbl_880E8530 in the object at
 * self->blocks[a->i].slots[a->j].obj; if it exists and is of type
 * lbl_88C697D0, hands it a new reference to a->ref (the callee takes
 * ownership of the reference slot).
 * Route: ltcg, /Oc. The name stays fn_882091F8.
 * Lever: the name string and the reference share the 0x50 stack slot in the
 * target; C block scopes do not share slots, a union of the two does
 * (separate locals put the reference at 0x54: 2 off). */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_ca_u32;
typedef unsigned char q5s_nmo25_ca_u8;

extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif

typedef struct Q5sNmo25CaRef { void *vt; volatile long refs; } Q5sNmo25CaRef;
typedef struct Q5sNmo25CaSlot { q5s_nmo25_ca_u32 a; void *obj; } Q5sNmo25CaSlot;
typedef struct Q5sNmo25CaBlk {
    char pad[0x20];
    Q5sNmo25CaSlot *slots;               /* +0x20 */
    char pad24[0x2c - 0x24];
} Q5sNmo25CaBlk;
typedef struct Q5sNmo25CaSelf { char pad[0x4c]; Q5sNmo25CaBlk *blks; } Q5sNmo25CaSelf;
typedef struct Q5sNmo25CaArg {
    char pad[8];
    q5s_nmo25_ca_u32 i, j;               /* +0x08, +0x0C */
    char pad10[4];
    Q5sNmo25CaRef *ref;                  /* +0x14 */
} Q5sNmo25CaArg;

extern const char lbl_880E8530[];
extern const char lbl_88C697D0[];
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void *ts4_name_list_find_881F68A0(void *list, char **name);
extern q5s_nmo25_ca_u8 ts4_loop_get_u32_off0_881CB498(void *c, const void *type);
extern void fn_881F1668(void *c, Q5sNmo25CaRef **ref);

/* 0x882091F8 */
void fn_882091F8(Q5sNmo25CaSelf *self, Q5sNmo25CaArg *a)
{
    union { char *s; Q5sNmo25CaRef *r; } u;
    void *c;
    void *obj = self->blks[a->i].slots[a->j].obj;
    ts4_assign_text_from_c_string(&u.s, lbl_880E8530);
    c = ts4_name_list_find_881F68A0(obj, &u.s);
    ts4_str_release(u.s);
    if (c && ts4_loop_get_u32_off0_881CB498(c, lbl_88C697D0)) {
        u.r = a->ref;
        if (u.r) _InterlockedIncrement(&u.r->refs);
        fn_881F1668(c, &u.r);
    }
}
