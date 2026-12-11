/* nearmiss: 33 off by shift, really one difference (no perm run); 0x8899F760 allocate(size, align 8, pool 2) under a heap scope tagged 0x45450AE7. Target keeps the hash constant in callee-saved r30 (lis r30 before the first call, ori, mr r4,r30) and so saves r28; ours re-materialises it with lis/ori r4 at the call. Known open blocker (matching-tips: hash constant in a callee-saved register). Tried: plain/struct-wrapped local id, forceinline ctor taking u32 / struct by value / struct pointer, C and C++. */
typedef unsigned int u32;
typedef struct Scope Scope;
typedef struct ScopeVt { void *slot0; void (*enter)(Scope *self); void (*leave)(Scope *self); } ScopeVt;
struct Scope { const ScopeVt *vt; void *saved; void *owner; };
extern const ScopeVt lbl_880F7AEC;
extern void *lbl_88D45B38;
extern void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
extern void *ts4_id_registry_find_88618998(void *reg, u32 id);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);

void *f(u32 size)
{
    Scope scope;
    void *p;
    void *heap = lbl_88D45B38;
    u32 id = 0x45450AE7;
    scope.vt = &lbl_880F7AEC;
    scope.saved = ts4_if_call_seq_fn_88883CD0_8860D250(heap);
    scope.owner = ts4_id_registry_find_88618998(heap, id);
    scope.vt->enter(&scope);
    p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 8, 0, 2);
    scope.vt->leave(&scope);
    return p;
}
