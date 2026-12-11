/* nearmiss: 1 off, BYTES IDENTICAL. The only difference is a relocation the target split lacks:
 * target `std r11,0x63f8(r10)` (the u64 start store into lbl_88D463F8 off its own lis) has no REFLO
 * in matching-b215's split, the candidate has one ("relocation layout differs (target 8, candidate 9)").
 * Same class as tips line ~3192 (literal loads with no relocation in the split): needs the split fixed or an
 * equivalent.json entry; no source change can pass fn_check.
 * nmo21 2026-12-03: profiling wrapper: start the global timer (lbl_88D463F8 {u64 start, accum; u32 running})
 * inline, call the hook at lbl_88D3E394(&self->f34, 2) into out->f4, stop it (ts4_if_call_seq_u32_off10_881907E8),
 * store the elapsed self->f48 delta into (*pp)->f1c.
 * check: chk.sh <this> fn_88191AE8=0x88191AE8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Q5sNmo21TmTimer { u64 start; u64 accum; u32 running; } Q5sNmo21TmTimer;
extern Q5sNmo21TmTimer lbl_88D463F8;
extern void fn_8857AFF0(u64 *now);
extern void ts4_if_call_seq_u32_off10_881907E8(Q5sNmo21TmTimer *t);
typedef u32 (*Q5sNmo21TmFn)(void *p, int n);
extern Q5sNmo21TmFn lbl_88D3E394;
typedef struct Q5sNmo21TmOut { u32 f0; u32 f4; } Q5sNmo21TmOut;
typedef struct Q5sNmo21TmCtx { char pad[0x1c]; u32 f1c; char pad2[0x40 - 0x20]; Q5sNmo21TmOut *out; } Q5sNmo21TmCtx;
typedef struct Q5sNmo21TmSelf { char pad[0x34]; char f34[0x14]; u32 f48; } Q5sNmo21TmSelf;
static __inline void q5s_nmo21_tm_start(Q5sNmo21TmTimer *t)
{
    u64 now;
    fn_8857AFF0(&now);
    t->running = 1;
    t->start = now;
}
int fn_88191AE8(Q5sNmo21TmSelf *self, Q5sNmo21TmCtx **pp)
{
    u32 base = self->f48;
    Q5sNmo21TmOut *o = (*pp)->out;
    q5s_nmo21_tm_start(&lbl_88D463F8);
    o->f4 = lbl_88D3E394(self->f34, 2);
    ts4_if_call_seq_u32_off10_881907E8(&lbl_88D463F8);
    (*pp)->f1c = self->f48 - base;
    return 1;
}
