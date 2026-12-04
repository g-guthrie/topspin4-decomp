/* nearmiss: 8 off; the two "release the string" arms call the same function (0x881A2570) with the
 * same argument, so the compiler cross-jumps them (else-if merges into one test; a guarded second arm
 * still tail-merges the first bl). The target keeps two separate bl 0x881A2570, which points to two
 * distinct callees in the original that linker ICF folded to one address. Blocker: ICF-folded callee
 * (no second symbol to call). Tried: else-if, cached local, two ifs, cast call, dead stores in arm 1.
 * Check: fn_check_ltcg.py <this> ts4_char_src_reset_881A2658=0x881A2658 --flags /Oc
 *   --include ts4_call_seq_u32_off0_881A2570 --context "flags(/Ob1):src/xbox360/fam4_refstr_000.c"
 *   --context src/xbox360/fk2_000.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4CharSrc Ts4CharSrc;
typedef void (*Ts4CharSrcFn)(Ts4CharSrc *self);
struct Ts4CharSrc { Ts4CharSrcFn next; u32 str; u32 pos; u32 cur; u32 line; u32 col; u8 eof; u8 f19; };
extern u32 ts4_call_seq_u32_off0_881A2570(u32 *str);
extern void ts4_if_get_u32_off4_881A26D8(Ts4CharSrc *self);
extern void fn_881A2728(Ts4CharSrc *self);

void ts4_char_src_reset_881A2658(Ts4CharSrc *self)
{
    if (self->next == ts4_if_get_u32_off4_881A26D8)
        ts4_call_seq_u32_off0_881A2570(&self->str);
    else if (self->next == fn_881A2728) {
#ifdef _MSC_VER
        if (&self->str)
#endif
            ts4_call_seq_u32_off0_881A2570(&self->str);
    }
    self->eof = 1;
    self->line = 1;
    self->col = 0;
    self->f19 = 1;
    self->next = 0;
}
