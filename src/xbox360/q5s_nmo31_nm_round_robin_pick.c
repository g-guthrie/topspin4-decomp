/* nmo31: 0x887DB7C8 collects candidates into a temporary u32 vector (fn_887DB1B0), takes the next one round-robin through the cursor at ctx+0x48 (wrapping to 0), writes it to *out, frees the vector, and returns whether *out is nonzero. The 7th callee argument is a 4-byte handle passed by value (Q5sNmo31RcH). Passing it as a struct makes the compiler reuse the callee-saved zero register (mr r9, r30). A plain 0 of any scalar type gives li r9, 0 (1 off). LTCG route, no context. */
typedef unsigned int u32;
typedef struct Q5sNmo31RpVec { u32 *begin, *end, *cap; } Q5sNmo31RpVec;
typedef struct Q5sNmo31RcH { u32 v; } Q5sNmo31RcH;
typedef struct Q5sNmo31RcCtx { char pad[0x48]; u32 cursor; } Q5sNmo31RcCtx;
extern void fn_887DB1B0(void *a, void *b, void *c, Q5sNmo31RcCtx *ctx, Q5sNmo31RpVec *v, u32 x, Q5sNmo31RcH z, u32 y);
extern void ts4_object_finalize(void *v);
extern void ts4_destroy_owned_object(void *p);

int ts4_round_robin_pick_887DB7C8(void *a, void *b, void *c, Q5sNmo31RcCtx *ctx, u32 *out, u32 x, u32 y)
{
    Q5sNmo31RpVec v;
    u32 n;
    Q5sNmo31RcH h;
    v.begin = 0; v.end = 0; v.cap = 0;
    h.v = 0;
    fn_887DB1B0(a, b, c, ctx, &v, x, h, y);
    n = v.end - v.begin;
    if (n) {
        if (ctx->cursor >= n)
            ctx->cursor = 0;
        { u32 i = ctx->cursor; u32 e = v.begin[i]; ctx->cursor = i + 1; *out = e; }
    }
    ts4_object_finalize(&v);
    if (*out) {
        if (v.begin)
            ts4_destroy_owned_object(v.begin);
        return 1;
    }
    if (v.begin)
        ts4_destroy_owned_object(v.begin);
    return 0;
}
