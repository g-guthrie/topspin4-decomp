/* Renderer singleton destructors 0x88720B70 and 0x88720E48 (sisters of 0x887205F0, see
 * q5s_nmo4_nm_rend_slot_owner_dtor.c). Each sets its own vtable, clears its instance pointer, destroys the owned
 * object, then runs the inlined destructor of the one-vector base (vtable lbl_880F3388): the pointer vector at +0x24
 * is freed through the main heap lbl_88D45B38, or the CRT free when there is no heap.
 * Match (nmo4 2026-12-02, LTCG /Oc, no context): the pointer to the owned member is taken before the vtable and
 * instance stores, so its load is scheduled after both while the instance pointer stays a plain global. Plain /Oc is
 * 3-10 off (the earlier agAS drafts). */
typedef struct RendSgl_PtrVec { void **first; void **last; void *alloc; } RendSgl_PtrVec;
typedef struct RendSgl_Owned { void *p; } RendSgl_Owned;

/* 0x88720B70 object: owned object at +0x48. */
typedef struct RendSgl_ObjB70 {
    void *vt;                 /* +0x00 */
    char p4[0x20];
    RendSgl_PtrVec v;         /* +0x24 */
    char p30[0x18];
    RendSgl_Owned owned;      /* +0x48 */
} RendSgl_ObjB70;

/* 0x88720E48 object: owned object at +0x44. */
typedef struct RendSgl_ObjE48 {
    void *vt;                 /* +0x00 */
    char p4[0x20];
    RendSgl_PtrVec v;         /* +0x24 */
    char p30[0x14];
    RendSgl_Owned owned;      /* +0x44 */
} RendSgl_ObjE48;

extern char lbl_880F23B8[], lbl_880F2610[], lbl_880F3388[];
extern void *lbl_88D45AB8;    /* instance of the lbl_880F23B8 class */
extern void *lbl_88D45AA8;    /* instance of the lbl_880F2610 class */
extern void *lbl_88D45B38;    /* main heap */
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_fn_881F04B8_886131F0(void *g, void **p, void *a);
void fn_885651F8(void **p);

static __inline void rend_sgl_owned_dtor(RendSgl_Owned *h)
{
    ts4_destroy_owned_object(h->p);
}

static __inline void rend_sgl_ptrvec_free(RendSgl_PtrVec *v)
{
    void **b = v->first;
    if (b) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b, v->alloc);
        else
            fn_885651F8(b);
    }
}

/* 0x88720B70 */
void ts4_rend_singleton_dtor_88720B70(RendSgl_ObjB70 *o)
{
    RendSgl_Owned *h = &o->owned;
    o->vt = lbl_880F23B8;
    lbl_88D45AB8 = 0;
    rend_sgl_owned_dtor(h);
    o->vt = lbl_880F3388;
    rend_sgl_ptrvec_free(&o->v);
}

/* 0x88720E48 */
void ts4_rend_singleton_dtor_88720E48(RendSgl_ObjE48 *o)
{
    RendSgl_Owned *h = &o->owned;
    o->vt = lbl_880F2610;
    lbl_88D45AA8 = 0;
    rend_sgl_owned_dtor(h);
    o->vt = lbl_880F3388;
    rend_sgl_ptrvec_free(&o->v);
}
