/* nearmiss: 1 off (LTCG /Oc); blocker: add operand order in the element-address sum (target `add r11,off,items`,
 * ours `add r11,items,off`). nmo21 2026-12-03: array-of-quads ctor (vtable lbl_880D5BBC, count, items from the
 * session heap, zero each 16-byte element). Tried: element pointer local (1 off), address-taken pointer copy (BG),
 * byte-offset counter inside the guard (B; 1), base/offset cast orders, u32 address arithmetic, pointer-to-field
 * (*pd)[i] (CG), inline helpers clr(q)/clr2(arr,i), C++ member Init and forceinline member, reversed stores,
 * i+items, word pointer, zero struct copy (22), /O1 /Os (5), /O2 (1).
 * nmo22 2026-12-03: dead pad-local grid (0..16 zeroed u32 pads) x two element-address forms (items base
 * local + i; byte-offset counter += 16): best stays 1 off (work/q5/tmp_nm/nmo22/qa).
 * check: fn_check_ltcg.py <this> fn_889320B8=0x889320B8 --flags /Oc */
typedef unsigned int u32;
typedef struct Q5sNmo21DrQaCtx { u32 f0[3]; void *heap; } Q5sNmo21DrQaCtx;
extern Q5sNmo21DrQaCtx *g_ts4_session_context;
extern char lbl_880D5BBC[];
extern void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 flags);
typedef struct Q5sNmo21DrQaQuad { u32 a, b, c, d; } Q5sNmo21DrQaQuad;
typedef struct Q5sNmo21DrQaArr { void *vt; Q5sNmo21DrQaQuad *items; u32 count; } Q5sNmo21DrQaArr;
Q5sNmo21DrQaArr *fn_889320B8(Q5sNmo21DrQaArr *self, u32 count)
{
    u32 i;
    self->count = count;
    self->vt = lbl_880D5BBC;
    self->items = (Q5sNmo21DrQaQuad *)ts4_node_dispatch_8860DCF8(g_ts4_session_context->heap, count * 16, 4, 2);
    for (i = 0; i < self->count; i++) {
        Q5sNmo21DrQaQuad *q = &self->items[i];
        q->a = 0;
        q->b = 0;
        q->c = 0;
        q->d = 0;
    }
    return self;
}
