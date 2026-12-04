/* ts4_locked_heap_alloc_88199548 @ 0x88199548 (/Oc, LTCG route).
 * Allocate from the global heap (lbl_88D45B38) under a scoped lock guard (vtable lbl_880F7AEC,
 * ctor 8860D648 inlined); alignment is self+0x7C, 1 when zero. The call is written in both
 * arms of an if/else: a ?: argument or a clamped local schedules the select early.
 */
typedef unsigned int u32;
typedef struct Q5sNmo20LkHeap Q5sNmo20LkHeap;
typedef struct Q5sNmo20LkGuard Q5sNmo20LkGuard;
typedef struct Q5sNmo20LkGuardVt {
    void (*f0)(Q5sNmo20LkGuard *g);
    void (*lock)(Q5sNmo20LkGuard *g);
    void (*unlock)(Q5sNmo20LkGuard *g);
} Q5sNmo20LkGuardVt;
struct Q5sNmo20LkGuard { const Q5sNmo20LkGuardVt *vt; void *ctx; void *owner; };
typedef struct Q5sNmo20LkSelf { char pad[0x7c]; u32 align; void *owner; } Q5sNmo20LkSelf;
extern const Q5sNmo20LkGuardVt lbl_880F7AEC;
extern Q5sNmo20LkHeap *lbl_88D45B38;
extern void *ts4_if_call_seq_fn_88883CD0_8860D250(Q5sNmo20LkHeap *g);
extern void *ts4_node_dispatch_with_target_88613268(Q5sNmo20LkHeap *heap, u32 size, u32 alignment, u32 flags, u32 pool);
static __inline void q5s_nmo20_lk_init(Q5sNmo20LkGuard *g, void *owner)
{
    g->vt = &lbl_880F7AEC;
    g->ctx = ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38);
    g->owner = owner;
}
void *ts4_locked_heap_alloc_88199548(Q5sNmo20LkSelf *self, u32 size)
{
    Q5sNmo20LkGuard g;
    void *p;
    q5s_nmo20_lk_init(&g, self->owner);
    g.vt->lock(&g);
    if (self->align)
        p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, self->align, 0, 2);
    else
        p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 1, 0, 2);
    g.vt->unlock(&g);
    return p;
}
