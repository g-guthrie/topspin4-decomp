/* nearmiss: 14 off (LTCG /Oc, no context). nmo21 2026-12-03.
 * 0x881908F8: ctor of the 0x9C-byte holder destroyed by ts4_hold_dtor_881909D0 (cl2_d.c): vt lbl_880DD208,
 * zero/-1 fields, fn pointers ts4_get_u32_lbl_88D3E374_881908D0/_881908E8 at +0x54/+0x58. Callers use the
 * fn_ name (d1_leaf_88190000_d.c), so keep it.
 * Solved: the second `li -1` register: +0x14/+0x28 are `u32 = 0xFFFFFFFF`, +0x30/+0x80 `int = -1`
 * (tip agAL: two equal constants = two field types).
 * Blocker: scheduling. Target: lis vt; li 0; li -1; li -1; stw +4; addi vt; stw +8; lis fn1; stb +c; lis fn2;
 * stw vt; ... (fn-pointer lis materialised late, vt stored after +4/+8/+c). Ours hoists every lis to the top
 * and stores vt first (14 off). A forceinline base-init helper on {+4,+8,+c} before the vt store gets the store
 * order right but still hoists the lis (17 off). Tried: vt first in source, fn stores first, fn-pointer types,
 * fn stores in their own sub-struct helper, rest of the body in a helper (with/without vt or the fn stores),
 * context fk_001.c + fk2_000.c (which define the two getters), plain route, /Os.
 * Also tried the form that matched the sibling ctor 881928F8 (q5s_nmo21_nm_svc_block_ctor.c): direct header
 * stores, vt, then the body through a force-inlined sub-struct helper (with or without the fn stores, with or
 * without a header helper): 17 off, vt still first and every lis hoisted.
 * check: fn_check_ltcg.py <this> fn_881908F8=0x881908F8 --flags /Oc */
typedef unsigned int u32; typedef unsigned char u8;
extern char lbl_880DD208[];
extern u32 ts4_get_u32_lbl_88D3E374_881908D0(void);
extern u32 ts4_get_u32_lbl_88D3E374_881908E8(void);
typedef struct Q5sNmo21HcObj {
    void *vt; u32 f4; u32 f8; u8 bc; u8 padd[3]; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; int f30;
    u8 pad34[0x20]; void *fn54; void *fn58; u8 pad5c[0x10]; u32 f6c; u32 f70; u8 pad74[8]; u32 f7c; int f80; u8 pad84[8];
    u32 f8c; u32 f90; u32 f94; u32 f98;
} Q5sNmo21HcObj;
Q5sNmo21HcObj *fn_881908F8(Q5sNmo21HcObj *self)
{
    self->f4 = 0;
    self->f8 = 0;
    self->bc = 0;
    self->vt = lbl_880DD208;
    self->f10 = 0;
    self->f14 = 0xFFFFFFFF;
    self->f18 = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0xFFFFFFFF;
    self->f2c = 0;
    self->f30 = -1;
    self->f6c = 0;
    self->f70 = 0;
    self->f7c = 0;
    self->f80 = -1;
    self->f8c = 0;
    self->f90 = 0;
    self->f94 = 0;
    self->f98 = 0;
    self->fn54 = (void *)ts4_get_u32_lbl_88D3E374_881908D0;
    self->fn58 = (void *)ts4_get_u32_lbl_88D3E374_881908E8;
    return self;
}
