/* nmo4 2026-12-02: MATCHED in src/xbox360/q5s_nmo4_nm_rend_singleton_dtors.c (LTCG /Oc, no context): pointer to the owned member taken before the vtable and instance stores; this draft can go. */
/* nmo4 2026-12-02: still 3 off plain (LTCG 3-10). Pointer-to-field vtable store before/after the global clear and pointer to the global (block or hoisted), both orders: 3 or 10. */
/* agAS near-miss (3 off, plain /Oc): singleton-clearing dtor. The target emits lis(vt) before lis(global) and stores the vtable before the global clear; writing the clear first gets the order of the lis pair wrong, writing it second (or LTCG ctx=[]) is 8-10 off. Same family as agAQ 88888C80. */
typedef struct PtrVec { void **first; void **last; void *alloc; } PtrVec;
typedef struct Obj { void *vt; char p4[0x20]; PtrVec v; char p30[0x14]; void *owned; } Obj;
extern char lbl_880F2610[], lbl_880F3388[];
extern void *lbl_88D45AA8;
extern void *lbl_88D45B38;
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_fn_881F04B8_886131F0(void *g, void **p, void *a);
void fn_885651F8(void **p);
static __inline void ptrvec_free(PtrVec *v)
{
    void **b = v->first;
    if (b) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b, v->alloc);
        else
            fn_885651F8(b);
    }
}
void fn_88720E48(Obj *o)
{
    lbl_88D45AA8 = 0;
    o->vt = lbl_880F2610;
    ts4_destroy_owned_object(o->owned);
    o->vt = lbl_880F3388;
    ptrvec_free(&o->v);
}
