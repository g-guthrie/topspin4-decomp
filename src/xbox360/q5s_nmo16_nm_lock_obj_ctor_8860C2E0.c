/* 0x8860C2E0 constructor: float at +4 from the pool literal 0.01666f (g_ts4_script_constants[79], pooled by the
 * LTCG link with pp1_pool_primer.c), clears +8/+0xC and the flags +0x10/+0x11, sets the vtable and the inner lock
 * vtable lbl_880D1F0C at +0x14, initialises the critical section at +0x18. The literal (lever BS) fixes the stb
 * +0x10 / addi r3,0x18 order. Supersedes drafts/me_8860C2E0_nearmiss.c (nmo16). */
extern char lbl_880F78DC[];
extern char lbl_880D1F0C[];
void RtlInitializeCriticalSection(void *cs);
typedef struct Q5sNmo16LockObj {
    void *vtbl;
    float f4;
    int f8;
    int fc;
    unsigned char b10;
    unsigned char b11;
    char pad[2];
    void *lockvt;
    char cs[0x1c];
} Q5sNmo16LockObj;

Q5sNmo16LockObj *ts4_lock_obj_ctor_8860C2E0(Q5sNmo16LockObj *self)
{
    self->f4 = 0.016659999266266823f;
    self->f8 = 0;
    self->vtbl = lbl_880F78DC;
    self->fc = 0;
    self->b10 = 0;
    self->b11 = 0;
    self->lockvt = lbl_880D1F0C;
    RtlInitializeCriticalSection(self->cs);
    return self;
}
