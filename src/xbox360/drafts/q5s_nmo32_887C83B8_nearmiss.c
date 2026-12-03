/* nearmiss: 8 off (register numbering of the first two releases); blocker: global anchor.
 * nmo32 2026-12-03: 0x887C83B8. Target addresses three adjacent globals (0x88D45A38/3C/40) off one
 * LTCG anchor lbl_88D45A40 with -8/-4/0 displacements. Release form `*pp = (void *)((dec(*pp) ? -1 : 0) & (u32)*pp)`
 * reproduces subfic/subfe/and. With positive offsets (extern lbl_88D45A34[4], [1..3]) the registers match
 * exactly (only displacements differ); with any negative-offset form ((&lbl)[-2], lbl[-2] on an array,
 * char-pointer -8, u32 index, g local) the first two releases use r9/r8/r7 instead of r11/r9/r11.
 * Separately defined globals give the right registers but no anchor. Likely needs the three globals defined
 * in the module (LTCG anchoring) - tooling gap.
 * Check: work/q5/tmp_nm/nmo32/chk.sh <this> fn_887C83B8=0x887C83B8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned short u16;
struct NmoRs_Obj {
    char pad[0x4c]; u16 h4c; char p4e[2]; u32 w50; u32 w54; u32 w58; void *reg;
    char p60[0xa4 - 0x60]; u32 wa4; u32 wa8;
};
extern void ts4_registry_dispatch_888860A0(void *p);
extern u32 ts4_if_atomic_interlocked_dec_88288530(void *res);
extern void *lbl_88D45A40;
static __inline void nmors_release(void **pp)
{
    if (*pp)
        *pp = (void *)((ts4_if_atomic_interlocked_dec_88288530(*pp) ? -1 : 0) & (u32)*pp);
}
void fn_887C83B8(struct NmoRs_Obj *self)
{
    void **g;
    self->wa8 = 0;
    self->w54 = 0;
    self->w58 = 0;
    self->h4c = 0;
    self->w50 = 0;
    self->wa4 = 0;
    if (self->reg) {
        ts4_registry_dispatch_888860A0(self->reg);
        self->reg = 0;
    }
    nmors_release(&(&lbl_88D45A40)[-2]);
    nmors_release(&(&lbl_88D45A40)[-1]);
    nmors_release(&lbl_88D45A40);
}
