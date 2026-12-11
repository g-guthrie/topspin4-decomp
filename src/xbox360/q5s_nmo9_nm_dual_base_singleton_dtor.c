/* Swing_DLL.xex 0x8861F380 (0x7C): destructor of a two-base singleton object.
 * Reinstalls the vtables at +0 (lbl_880F7E00) and +4 (lbl_880F7E14), frees the owned buffer at +0x20 when it is
 * set, runs the +4 base destructor 0x88617D28 on this+4, then reinstalls the +0 base vtable lbl_880F7DEC and clears
 * the singleton pointer lbl_88D45B40.
 * Match (nmo9 2026-12-02, LTCG /Oc): the buffer is a one-pointer struct freed through an inline helper that takes
 * a pointer to it. Testing the field directly hoists the +0x20 load above the vtable stores (10 off); volatile
 * vtable stores plus a volatile read give 2 off (mr r31 scheduled after the first store); doing the vtable store
 * and free inside a +4 sub-object helper gives 5 off. */
typedef struct Q5sNmo9MiBuf { void *p; } Q5sNmo9MiBuf;
typedef struct Q5sNmo9MiSub { const void *vt; char pad4[0x18]; Q5sNmo9MiBuf buf; } Q5sNmo9MiSub;
typedef struct Q5sNmo9MiObj { const void *vt; Q5sNmo9MiSub sub; } Q5sNmo9MiObj;
extern const char lbl_880F7E00[];
extern const char lbl_880F7E14[];
extern const char lbl_880F7DEC[];
extern void *lbl_88D45B40;
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
static void q5s_mi_buf_free(Q5sNmo9MiBuf *b) { if (b->p) ts4_destroy_owned_object(b->p); }
void ts4_dual_base_singleton_dtor_8861F380(Q5sNmo9MiObj *self)
{
    self->vt = lbl_880F7E00;
    self->sub.vt = lbl_880F7E14;
    q5s_mi_buf_free(&self->sub.buf);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(&self->sub);
    self->vt = lbl_880F7DEC;
    lbl_88D45B40 = 0;
}
