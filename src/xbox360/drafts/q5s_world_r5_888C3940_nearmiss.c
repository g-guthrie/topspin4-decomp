/* nearmiss: ~9 off; blocker: target keeps a clrlwi of a zero u8 before the byte stores, the shape of a cross-module LTCG-inlined callee with a u8 parameter (tri reset helper) whose body is not in any matched source yet. Map: f=0x888C3940 */
struct Heap;
typedef struct HeapVt { void *s[17]; unsigned char (*contains)(struct Heap *, unsigned int); } HeapVt;
typedef struct Heap { HeapVt *vt; char pad[0x164]; int base; unsigned int end; } Heap;
unsigned char cc(Heap *h, unsigned int addr)
{
    if (h->base == 0)
        return h->vt->contains(h, addr);
    return (unsigned int)h->base <= addr && addr < h->end;
}
