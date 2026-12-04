/* nearmiss (nmo3 2026-12-02): 0x886078B0 and 0x88607938 (same shape, vectors a at ctx+0x1c/+0x20 and b at ctx+0x10/+0x14)
 * are 2 off each on LTCG /Oc: the target loads end (lwz r30,0x20) before begin (lwz r3,0x1c); we load begin first.
 * Erase-by-value from a u32 handler vector: it = find(begin, end, &value) (0x881ABC10); if found, memmove the tail
 * down (0x88562DC0) and pop one element.
 * Tried: end/begin locals in both orders, an inline find wrapper, assignment inside the call argument, an inline end
 * accessor, early return, C++ vector members (hlx.cpp), /O1 /Os /O2 /Ox, regalloc_mutate search (1 candidate).
 * With context me_ts4_find_u32_unrolled_881ABC10.c (also flags(/Ob0)) the load order becomes right but LTCG then keeps
 * values in volatile r8/r9 across the call (size 0x7c), so the callee's register knowledge is the remaining blocker.
 * Scratch: work/q5/tmp_nm/nmo3/hl*.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo3HlVec { u32 *begin; u32 *end; } Q5sNmo3HlVec;
typedef struct Q5sNmo3HlCtx { u8 pad[0x10]; Q5sNmo3HlVec b; u8 pad2[4]; Q5sNmo3HlVec a; } Q5sNmo3HlCtx;
typedef struct Q5sNmo3HlSvc { u8 pad[4]; Q5sNmo3HlCtx *ctx; } Q5sNmo3HlSvc;
extern Q5sNmo3HlSvc *lbl_88D45B1C;
extern u32 *fn_881ABC10(u32 *first, u32 *last, u32 *key);
extern void fn_88562DC0(void *dst, const void *src, u32 n);

void ts4_handler_remove_a_886078B0(u32 value)
{
    Q5sNmo3HlSvc *s = lbl_88D45B1C;
    u32 *end = s->ctx->a.end;
    u32 *it = fn_881ABC10(s->ctx->a.begin, end, &value);
    if (end != it) {
        Q5sNmo3HlVec *v = &s->ctx->a;
        u32 *src = it + 1;
        if (src != v->end)
            fn_88562DC0(it, src, (char *)v->end - (char *)src);
        v->end--;
    }
}
