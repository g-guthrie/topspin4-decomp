/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): vector deleting destructors of two engine classes (eng subsystem,
 * Q5S round 3; siblings of d2a_vector_deleting_destructor_88270E28.c).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_vec_dtors.json (context list from --auto-context).
 *
 * flags & 2: array delete; the element count sits before the array (base - 4 for the 0x3C class, base - 16
 * for the 0x50 class), elements are destroyed last to first, and the block goes back through
 * ts4_registry_dispatch_888860A0 when flags & 1. Otherwise the scalar destructor runs and
 * ts4_tsu_cleanup_end frees the object when flags & 1.
 */
typedef unsigned int u32;

extern void ts4_registry_dispatch_888860A0(void *p);
extern void ts4_tsu_cleanup_end(void *p);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_lbl_880F43E8_88679F48(void *p);
extern char lbl_880F43E0[];   /* vtable of the 0x50 class (refs 0x882710A0) */
extern char lbl_880F43E8[];   /* vtable of the 0x3C class (refs 0x88270F58) */
extern char lbl_880F436C[];   /* base-class vtable of the 0x3C class */

typedef struct Ts4Owned3C {
    void *vtbl;                                  /* +0x00 */
    char pad_004[8];
    void *owned;                                 /* +0x0C destroyed with the object */
    char pad_010[0x2c];
} Ts4Owned3C;

typedef struct Ts4Obj50 {
    void *vtbl;                                  /* +0x00 */
    char pad_004[0x4c];
} Ts4Obj50;

/* Swing_DLL.xex 0x88270F58 */
void *ts4_owned3c_vector_deleting_dtor_88270F58(Ts4Owned3C *self, u32 flags)
{
    if (flags & 2) {
        int *base = (int *)self - 1;
        int n = *base;
        Ts4Owned3C *e = self + n;
        int i;
        for (i = n - 1; i >= 0; --i) {
            --e;
            e->vtbl = lbl_880F43E8;
            if (e->owned)
                ts4_destroy_owned_object(e->owned);
            e->vtbl = lbl_880F436C;
        }
        if (flags & 1)
            ts4_registry_dispatch_888860A0(base);
        return base;
    }
    ts4_if_call_seq_lbl_880F43E8_88679F48(self);
    if (flags & 1)
        ts4_tsu_cleanup_end(self);
    return self;
}

/* Swing_DLL.xex 0x882710A0 */
void *ts4_obj50_vector_deleting_dtor_882710A0(Ts4Obj50 *self, u32 flags)
{
    if (flags & 2) {
        char *base = (char *)self - 16;
        int n = *(int *)base;
        Ts4Obj50 *e = self + n;
        int i;
        for (i = n - 1; i >= 0; --i) {
            --e;
            e->vtbl = lbl_880F43E0;
        }
        if (flags & 1)
            ts4_registry_dispatch_888860A0(base);
        return base;
    }
    self->vtbl = lbl_880F43E0;
    if (flags & 1)
        ts4_tsu_cleanup_end(self);
    return self;
}
