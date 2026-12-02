/* nearmiss: 17 off; dead r31 save after base ctor (LTCG return-this / clobber knowledge of fn_887F4708)
 * Swing_DLL.xex 0x887F4BA0 (0x64, LTCG /Oc): derived ctor. Calls the base ctor fn_887F4708 (0x100), stores the
 * vtable lbl_880E4528, clears +0xd8/+0xdc/+0xe4, copies lbl_88D45B1C->f27c into +0xd8/+0xdc and clears +0xe0.
 * The target saves r31 (= self) across the call but then stores through r3 (the base ctor returns this), so r31 is a
 * dead save. Same family as 887F4C18 in eq_q5_forwarders.c (12 off).
 * nmo9 2026-12-02 tried:
 *   - this C form: 17 off, size 0x68 vs 0x64 (stores use r31; extra mr r3,r31);
 *   - `return fn_887F4708(self)` result used as the base for the stores: 22 off;
 *   - C++ ctor (??0Q5sNmo9RtObj@@QAA@XZ) deriving from an out-of-line base ctor: 17 off;
 *   - a scratch context defining the base ctor as a non-clobbering noinline stub with `return s`: the r31 save goes
 *     away and the stores use r3 (no dead save); a clobbering stub keeps r31 but the stores use r31.
 * The target shape (dead r31 save + use of r3) probably needs the real fn_887F4708 as an LTCG context, so it can
 * only be solved after 887F4708 is matched.
 * Check: fn_check_ltcg.py <this> ts4_rt_ctor_887F4BA0=0x887F4BA0 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef struct Q5sNmo9RtEng { char pad[0x27c]; u32 f27c; } Q5sNmo9RtEng;
typedef struct Q5sNmo9RtObj { const void *vt; char pad4[0xd8 - 4]; u32 fd8; u32 fdc; u32 fe0; u32 fe4; } Q5sNmo9RtObj;
extern Q5sNmo9RtEng *lbl_88D45B1C;
extern const void *lbl_880E4528[];
extern Q5sNmo9RtObj *fn_887F4708(Q5sNmo9RtObj *s);
Q5sNmo9RtObj *ts4_rt_ctor_887F4BA0(Q5sNmo9RtObj *self)
{
    fn_887F4708(self);
    self->vt = lbl_880E4528;
    self->fd8 = 0;
    self->fdc = 0;
    self->fe4 = 0;
    self->fd8 = lbl_88D45B1C->f27c;
    self->fdc = lbl_88D45B1C->f27c;
    self->fe0 = 0;
    return self;
}
