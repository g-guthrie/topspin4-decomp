/* nearmiss: 7 off (0x88202DF0 script pick/update; candidate name fn_88202DF0).
 * nmo15 2026-12-02: check: tools/fn_check_ltcg.py <this> fn_88202DF0=0x88202DF0 --flags /Oc
 * Matched: inc+dec of the +0x50 holder, Lua lookup + element (result pointer in a local gives the mr r10),
 * text/holder slots in one struct {s, h} (gives s at 0x50, h at 0x54; separate locals swap the slots).
 * Residue: the target loads s and h.p straight into r28/r31 (lever AH); here they go via r10/r11 + mr.
 * Volatile members fix the direct loads but swap r28/r29 (idx vs s) and drop the strcmp copy of *name
 * (target: lwz r5,0(r30); mr r11,r28; mr r10,r5), size 0x158. Tried: decl order, block-scoped h,
 * inline strcmp wrapper, *name in a local, compare through char *const * helper. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
extern long _InterlockedIncrement(long volatile *value);
extern long _InterlockedDecrement(long volatile *value);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
#else
#include <string.h>
extern long _InterlockedIncrement(long volatile *value);
extern long _InterlockedDecrement(long volatile *value);
#endif
typedef struct Q5sNmo15ScTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    u32 w5, w6;
} Q5sNmo15ScTmp;
typedef struct Q5sNmo15ScRc {
    const void *vt;
    long rc;        /* +0x04 */
    u8 pad8[0x68];
    u8 cfg[0x34];   /* +0x70 */
    u8 xa4, xa5;
    u8 xa6;         /* +0xA6 */
} Q5sNmo15ScRc;
typedef struct Q5sNmo15ScHold { Q5sNmo15ScRc *p; } Q5sNmo15ScHold;
typedef struct Q5sNmo15ScAlloc Q5sNmo15ScAlloc;
typedef struct Q5sNmo15ScAllocVt { void *f0; void *f4; void (*free)(Q5sNmo15ScAlloc *a, void *hdr); } Q5sNmo15ScAllocVt;
struct Q5sNmo15ScAlloc { Q5sNmo15ScAllocVt *vt; };
typedef struct Q5sNmo15ScHdr { Q5sNmo15ScAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo15ScHdr;
typedef struct Q5sNmo15ScObj {
    u8 pad0[0x50];
    Q5sNmo15ScRc *target; /* +0x50 */
} Q5sNmo15ScObj;
extern void fn_88837880(Q5sNmo15ScTmp *t, void *obj, const char *key);
extern Q5sNmo15ScTmp *ts4_call_seq_u32_off10_88837820(Q5sNmo15ScTmp *out, Q5sNmo15ScTmp *t, int idx);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15ScTmp *t);
extern void *ts4_assign_text_from_c_string(char **out, const char *s);
extern u32 *ts4_if_get_u32_off4_881E9010(Q5sNmo15ScHold *out, void *g, char **key);
extern long ts4_if_atomic_interlocked_dec_881876D0(Q5sNmo15ScRc *p);
extern void fn_888371F8(Q5sNmo15ScTmp *t, int idx);
extern void fn_88203A00(Q5sNmo15ScObj *self);
extern void *lbl_88D41FC4;
extern const char lbl_880E9B2C[];

void fn_88202DF0(Q5sNmo15ScObj *self, char **name, int idx)
{
    Q5sNmo15ScRc *p = self->target;
    Q5sNmo15ScTmp t;
    Q5sNmo15ScTmp e;
    Q5sNmo15ScTmp *pe;
    struct { char *s; Q5sNmo15ScHold h; } l;
    char *ps;
    Q5sNmo15ScRc *q;
    Q5sNmo15ScHdr *hd;
    if (p != 0) {
        _InterlockedIncrement(&p->rc);
        ts4_if_atomic_interlocked_dec_881876D0(p);
    }
    fn_88837880(&t, p->cfg, lbl_880E9B2C);
    pe = ts4_call_seq_u32_off10_88837820(&e, &t, idx);
    ts4_assign_text_from_c_string(&l.s, pe->v.data + 0x18);
    ts4_lua_ref_reset_881B19A0(&e);
    ts4_if_get_u32_off4_881E9010(&l.h, lbl_88D41FC4, name);
    ps = l.s;
    q = l.h.p;
    if (q != 0) {
        if (strcmp(ps, *name) != 0)
            fn_888371F8(&t, idx);
        q->xa6 = 1;
        fn_88203A00(self);
        ts4_if_atomic_interlocked_dec_881876D0(q);
    }
    hd = (Q5sNmo15ScHdr *)(ps - 0x10);
    if (_InterlockedDecrement(&hd->refs) == 0)
        hd->alloc->vt->free(hd->alloc, hd);
    ts4_lua_ref_reset_881B19A0(&t);
}
