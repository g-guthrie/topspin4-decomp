/* nmo4 2026-12-02: MATCHED in src/xbox360/q5s_nmo4_nm_rmod_base_ctor.c (LTCG /Oc, no context): clear t[0].start through a pointer to the field (lever N); this draft can go. */
/* nearmiss: 6 off (LTCG, /Oc, no context), store scheduling only; same instructions and size 0xA4.
 * Target emits the allocator temporary's 'stw r30,0x50(r1)' first (before 'addi r3,r1,0x50' and the vtable
 * store) and the five zero stores +4,+8,+0xC,+0x14,+0x1C together before the call; this candidate emits the
 * first zero store ('stw r30,4(r3)') in that slot and the temporary's store last. The source position of
 * 'tmp = 0' does not change the output (top of function, between the stores, inside the vector inline,
 * through an outer forceinline ctor taking &tmp); reordering the zero stores only changes which one takes
 * the first slot (perm_auto 100 s: best 4 off with +8 first).
 * What it does: constructor of the base with vtable lbl_880F3388 (its destructor is inlined in
 * q5s_rend_dtor_heapbuf.c): zeroes four {start, elapsed} timers at +4, builds the engine vector at +0x24,
 * clears +0x34 and then restarts each timer from the clock word lbl_88D45B1C->+0x27C. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32; typedef unsigned char u8;
#define FI static __forceinline
extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);
extern char lbl_880F3388[];
typedef struct G { u8 p[0x27c]; u32 now; } G;
extern G *lbl_88D45B1C;
typedef struct AVec { u32 begin, end, ctx, cap; } AVec;
typedef struct Timer { u32 start, elapsed; } Timer;
typedef struct Self { void *vt; Timer t[4]; AVec items; u32 m34; } Self;
FI void avec_init(AVec *v) { u32 tmp = 0; ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp); v->begin = 0; v->end = 0; v->ctx = 0; ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx); v->cap = 0; }
FI void timer_reset(Timer *t) { t->start = lbl_88D45B1C->now; t->elapsed = 0; }
Self *f(Self *s)
{
    s->vt = lbl_880F3388;
    s->t[0].start = 0; s->t[0].elapsed = 0; s->t[1].start = 0; s->t[2].start = 0; s->t[3].start = 0;
    avec_init(&s->items);
    s->m34 = 0;
    timer_reset(&s->t[0]); timer_reset(&s->t[1]); timer_reset(&s->t[2]); timer_reset(&s->t[3]);
    return s;
}
