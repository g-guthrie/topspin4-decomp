/* ts4_heap_realloc_881995E8 @ 0x881995E8 (/Oc, LTCG route).
 * Allocator realloc: alloc through vtable slot 0x14, copy min(old size from the range owner, size), free.
 * The min is written `old >= size ? size : old` (the `<` form swaps the select arms).
 */
typedef unsigned int u32;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo20RaHeap Q5sNmo20RaHeap;
typedef struct Q5sNmo20RaAlloc Q5sNmo20RaAlloc;
typedef struct Q5sNmo20RaAllocVt {
    void *f0, *f4, *f8, *fc, *f10;
    void *(*alloc)(Q5sNmo20RaAlloc *a, u32 size, u32 extra);
} Q5sNmo20RaAllocVt;
struct Q5sNmo20RaAlloc { const Q5sNmo20RaAllocVt *vt; };
typedef struct Q5sNmo20RaOwner Q5sNmo20RaOwner;
typedef struct Q5sNmo20RaOwnerVt {
    void *f[14];
    u32 (*size_of)(Q5sNmo20RaOwner *o, void *p);
} Q5sNmo20RaOwnerVt;
struct Q5sNmo20RaOwner { const Q5sNmo20RaOwnerVt *vt; };
extern Q5sNmo20RaHeap *lbl_88D45B38;
extern Q5sNmo20RaOwner *ts4_find_range_owner_8860D360(Q5sNmo20RaHeap *registry, void *key);
extern void ts4_registry_dispatch_888860A0(void *p);
void *ts4_heap_realloc_881995E8(Q5sNmo20RaAlloc *self, void *p, u32 size, u32 extra)
{
    void *np;
    u32 old;
    if (p == 0)
        return self->vt->alloc(self, size, extra);
    if (size == 0) {
        ts4_registry_dispatch_888860A0(p);
        return 0;
    }
    np = self->vt->alloc(self, size, extra);
    {
        Q5sNmo20RaOwner *o = ts4_find_range_owner_8860D360(lbl_88D45B38, p);
        old = o->vt->size_of(o, p);
    }
    memcpy(np, p, old >= size ? size : old);
    ts4_registry_dispatch_888860A0(p);
    return np;
}
