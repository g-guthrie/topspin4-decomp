/* nearmiss: 4 off (LTCG /Oc); nmo22 2026-12-03. 0x88189330 (and its twin 0x881893A0): allocate a
 * 0x98-byte ball emitter from heap lbl_88D45B38, run ts4_ball_emitter_ctor_888AF5C0, zero +0x90 and set
 * the vtable lbl_880DC930.
 * Residue: register swap r10/r11 between the vtable lis and the zero (target lis r10 / li r11).
 * Only the store order variants in work/q5/tmp_nm/nmo22/sm were tried; candidate for lever N or a C++ derived
 * ctor with an inline base call.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_88189330=0x88189330 --flags /Oc */
typedef unsigned int u32;
extern void *lbl_88D45B38;
extern char lbl_880DC930[];
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a3, u32 flags);
typedef struct Q5sNmo22SmEm { void *vt; char pad[0x8c]; u32 f90; u32 f94; } Q5sNmo22SmEm;
extern Q5sNmo22SmEm *ts4_ball_emitter_ctor_888AF5C0(void *p);
Q5sNmo22SmEm *fn_88189330(void)
{
    void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x98, 4, 0, 2);
    if (mem) {
        Q5sNmo22SmEm *e = ts4_ball_emitter_ctor_888AF5C0(mem);
        e->f90 = 0;
        e->vt = lbl_880DC930;
        return e;
    }
    return 0;
}
