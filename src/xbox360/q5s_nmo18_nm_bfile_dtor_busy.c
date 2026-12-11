/* Two methods of the buffered file object family (vtables lbl_880DD434 / base lbl_880DD088).
 *   0x88193C70 destructor body: clear +0x84, release the counted reference at +0x64, destroy the
 *              handle sub-object at +0x24 (vtable lbl_880DCF20, close handle +0x28 and clear it),
 *              release the reference at +0x20, then reset to the base vtable.
 *   0x88193FB0 predicate on *pp: 1 while +0x80 or +0x48 is set or the +0x20 object's +0x18 word is set;
 *              else whether ts4_tailcall_fn_88582F30_8857A128(handle +0x28, 0) returned 0.
 * Route: LTCG, /Oc. The predicate needs its busy test as a separate inline with early returns to get
 * the target's block order. Both keep their fn_ names because other sources call them by those names. */
typedef unsigned int u32;
extern char lbl_880DD434[], lbl_880DCF20[], lbl_880DD088[];
extern void ts4_if_atomic_interlocked_dec_881876D0(void *);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(void *);
extern int ts4_tailcall_fn_88582F30_8857A128(void *h, int b);
typedef struct Q5sNmo18DtSub { void *vt; void *h; } Q5sNmo18DtSub;
typedef struct Q5sNmo18DtObj {
    void *vt;
    u32 f4[7];
    void *ref20;
    Q5sNmo18DtSub sub;
    u32 f2c[7];
    void *f48;
    u32 f4c[6];
    void *ref64;
    u32 f68[6];
    int f80;
    u32 f84;
} Q5sNmo18DtObj;
static __inline void q5s_nmo18_dt_release(void **p)
{
    if (*p != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(*p);
        *p = 0;
    }
}
static __inline void q5s_nmo18_dt_sub_dtor(Q5sNmo18DtSub *sub)
{
    sub->vt = lbl_880DCF20;
    if (sub->h != 0) {
        ts4_if_get_u32_lbl_88C32048_8857A1E0(sub->h);
        sub->h = 0;
    }
}
void fn_88193C70(Q5sNmo18DtObj *self)
{
    self->f84 = 0;
    self->vt = lbl_880DD434;
    q5s_nmo18_dt_release(&self->ref64);
    q5s_nmo18_dt_sub_dtor(&self->sub);
    q5s_nmo18_dt_release(&self->ref20);
    self->vt = lbl_880DD088;
}
typedef struct Q5sNmo18DtRef { u32 f0[6]; int f18; } Q5sNmo18DtRef;
typedef struct Q5sNmo18DtObj2 {
    void *vt;
    u32 f4[7];
    Q5sNmo18DtRef *ref20;
    u32 f24;
    void *h28;
    u32 f2c[7];
    int f48;
    u32 f4c[13];
    int f80;
} Q5sNmo18DtObj2;
static __inline int q5s_nmo18_dt_busy(Q5sNmo18DtObj2 *o)
{
    if (o->f80 != 0 || o->f48 != 0) return 1;
    if ((long)o->ref20 != 0 && o->ref20->f18 != 0) return 1;
    return 0;
}
static __inline int q5s_nmo18_dt_eof(Q5sNmo18DtObj2 *o)
{
    return ts4_tailcall_fn_88582F30_8857A128(o->h28, 0) == 0;
}
int fn_88193FB0(Q5sNmo18DtObj2 **pp)
{
    Q5sNmo18DtObj2 *o = *pp;
    if (q5s_nmo18_dt_busy(o)) return 1;
    return q5s_nmo18_dt_eof(o);
}
