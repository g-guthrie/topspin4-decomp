/* 0x88721F10: constructor of the render-module base with vtable lbl_880F3388 (its destructor is inlined in
 * q5s_rend_dtor_heapbuf.c; derived constructors such as 0x887245B0 call this first). Clears four {start, elapsed}
 * timers at +4, builds the engine-heap vector at +0x24 (allocator temporary, then the context word), clears +0x34
 * and restarts each timer from the clock word at lbl_88D45B1C->+0x27C.
 * Match (nmo4 2026-12-02, LTCG /Oc, no context): the first timer's start is cleared through a pointer to the field
 * (lever N); a plain store put it in the first store slot ahead of the allocator temporary (6 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RmodBase_Globals { u8 pad[0x27c]; u32 now; } RmodBase_Globals;
typedef struct RmodBase_Vec { u32 begin, end, ctx, cap; } RmodBase_Vec;
typedef struct RmodBase_Timer { u32 start, elapsed; } RmodBase_Timer;
typedef struct RmodBase {
    void *vt;                 /* +0x00 */
    RmodBase_Timer t[4];      /* +0x04 */
    RmodBase_Vec items;       /* +0x24 */
    u32 m34;                  /* +0x34 */
} RmodBase;

extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);
extern char lbl_880F3388[];
extern RmodBase_Globals *lbl_88D45B1C;

static __forceinline void rmod_base_vec_init(RmodBase_Vec *v)
{
    u32 tmp = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp);
    v->begin = 0;
    v->end = 0;
    v->ctx = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx);
    v->cap = 0;
}

static __forceinline void rmod_base_timer_restart(RmodBase_Timer *t)
{
    t->start = lbl_88D45B1C->now;
    t->elapsed = 0;
}

RmodBase *ts4_rmod_base_ctor_88721F10(RmodBase *s)
{
    s->vt = lbl_880F3388;
    { u32 *p = &s->t[0].start; *p = 0; }
    s->t[0].elapsed = 0;
    s->t[1].start = 0;
    s->t[2].start = 0;
    s->t[3].start = 0;
    rmod_base_vec_init(&s->items);
    s->m34 = 0;
    rmod_base_timer_restart(&s->t[0]);
    rmod_base_timer_restart(&s->t[1]);
    rmod_base_timer_restart(&s->t[2]);
    rmod_base_timer_restart(&s->t[3]);
    return s;
}
