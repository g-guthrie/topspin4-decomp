/* Swing_DLL.xex 0x88152ED8: STLport-style vector<0x208-byte item>::reserve(3). The allocator proxy sits at +8
 * (heap handle, then the capacity pointer at +0xc). Plain route, /Oc.
 * Supersedes drafts/me_88152ED8_nearmiss.c. What made it match: the allocate-and-copy path as its own inline
 * returning the new block, the heap handle read through the vector before the proxy address is formed, and the
 * copy loop's destination offset computed inside the first != last guard. */
typedef struct Item { int w[130]; } Item;
typedef struct Alloc { void *h; } Alloc;
typedef struct Vec { Item *begin; Item *end; Alloc alloc; Item *cap; } Vec;
extern void *lbl_88D45B38;
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned size, unsigned align, void *owner);
void ts4_if_call_seq_fn_881F04B8_886131F0(void *g, void *p, void *h);
void fn_885651F8(void *p);
static __inline void deallocate(Alloc *a, Item *p)
{
    if (p) {
        if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, p, a->h);
        else fn_885651F8(p);
    }
}
static __inline void ucopy(Item *first, Item *last, Item *dest)
{
    if (first != last) {
        int off = (char *)dest - (char *)first;
        do {
            Item *d = (Item *)((char *)first + off);
            if (d) *d = *first;
            ++first;
        } while (first != last);
    }
}
static __inline void *get_h(Vec *v) { return v->alloc.h; }
static __inline Item *allocate2(void *h, unsigned n, Alloc *a) { return (Item *)ts4_node_alloc_for_owner_88613570(h, n * 520, 4, a); }
static __inline Item *alloc_and_copy(Vec *v, unsigned n, Item *first, Item *last)
{
    Item *r = allocate2(get_h(v), n, &v->alloc);
    ucopy(first, last, r);
    return r;
}
static __inline void clear(Vec *v) { deallocate(&v->alloc, v->begin); }
void ts4_vector_reserve3_88152ED8(Vec *v)
{
    if ((unsigned)(v->cap - v->begin) < 3) {
        unsigned size = v->end - v->begin;
        Item *tmp;
        if (v->begin) {
            tmp = alloc_and_copy(v, 3, v->begin, v->end);
            clear(v);
        } else {
            tmp = allocate2(get_h(v), 3, &v->alloc);
        }
        v->begin = tmp;
        v->end = tmp + size;
        v->cap = tmp + 3;
    }
}
