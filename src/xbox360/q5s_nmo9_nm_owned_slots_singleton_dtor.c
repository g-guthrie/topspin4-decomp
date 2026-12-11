/* Swing_DLL.xex 0x8895B408 (0xd0): singleton service dtor (instance lbl_88D45870, vt lbl_880D5050).
 * Frees the owned members from the back of the object to the front: +0xfc (if set), two owned-pointer
 * slots via 881A6A00 (+0xec, +0xdc), then +0xd0/+0xc4 (if set), +0x84/+0x78 (always), +0x60 (if set),
 * +0x50/+0x44/+0x38 (always), +0x28 (if set); then the base dtor 88617D28.
 * Lever: each owned pointer is a one-field struct freed through an inline helper (as 8895FED0). */
typedef struct Q5sNmo9OwRef { void *p; } Q5sNmo9OwRef;
typedef struct Q5sNmo9OwPtr { void *p; char pad4[0xc]; } Q5sNmo9OwPtr;
typedef struct Q5sNmo9OwObj {
    const void *vt;
    char pad4[0x24];
    Q5sNmo9OwRef r28; char pad2c[0xc];
    Q5sNmo9OwRef v38; char pad3c[0x8];
    Q5sNmo9OwRef v44; char pad48[0x8];
    Q5sNmo9OwRef v50; char pad54[0xc];
    Q5sNmo9OwRef r60; char pad64[0x14];
    Q5sNmo9OwRef v78; char pad7c[0x8];
    Q5sNmo9OwRef v84; char pad88[0x3c];
    Q5sNmo9OwRef rc4; char padc8[0x8];
    Q5sNmo9OwRef rd0; char padd4[0x8];
    Q5sNmo9OwPtr pdc;
    Q5sNmo9OwPtr pec;
    Q5sNmo9OwRef rfc;
} Q5sNmo9OwObj;
extern const char lbl_880D5050[];
extern void *lbl_88D45870;
extern void ts4_destroy_owned_object(void *p);
extern void ts4_owned_ptr_free_881A6A00(Q5sNmo9OwPtr *p);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
static void q5s_ow_free(Q5sNmo9OwRef *r) { if (r->p) ts4_destroy_owned_object(r->p); }
static void q5s_ow_free_always(Q5sNmo9OwRef *r) { ts4_destroy_owned_object(r->p); }
void ts4_owned_slots_singleton_dtor_8895B408(Q5sNmo9OwObj *self)
{
    self->vt = lbl_880D5050;
    lbl_88D45870 = 0;
    q5s_ow_free(&self->rfc);
    ts4_owned_ptr_free_881A6A00(&self->pec);
    ts4_owned_ptr_free_881A6A00(&self->pdc);
    q5s_ow_free(&self->rd0);
    q5s_ow_free(&self->rc4);
    q5s_ow_free_always(&self->v84);
    q5s_ow_free_always(&self->v78);
    q5s_ow_free(&self->r60);
    q5s_ow_free_always(&self->v50);
    q5s_ow_free_always(&self->v44);
    q5s_ow_free_always(&self->v38);
    q5s_ow_free(&self->r28);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
