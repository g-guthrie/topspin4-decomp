/* 0x882299A0: std::vector<0x120-byte item> grow step without an insert (allocate max(2*size, size+1), copy [begin, where), end = new prefix end; copy fn_882346E8, old storage released by ts4_if_call_seq_u32_off4_88229A78(v)); allocator member at +8 (ts4_node_alloc_for_owner_88613570; free via 0x886131F0 or fn_885651F8). */
/* Matched on /Oc plain and LTCG (work/army/ME/v.py chk); PREFIX form of the grow-append template (model 0x882289F8). */
typedef struct Item { int w[72]; } Item;
typedef struct Alloc { void *h; } Alloc;
typedef struct Vec { Item *begin; Item *end; Alloc alloc; Item *cap; } Vec;
void ts4_if_call_seq_u32_off4_88229A78(Vec *v);
extern void *lbl_88D45B38;
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned size, unsigned align, void *owner);
static __inline Item *allocate(Alloc *a, unsigned n) { return (Item *)ts4_node_alloc_for_owner_88613570(a->h, n * 288, 16, a); }
void fn_882346E8(Item *d, const Item *s);
static __inline void construct(Item *d, const Item *s) { fn_882346E8(d, s); }
static __inline Item *ucopy(Item *first, Item *last, Item *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) construct(dest, first);
    return dest;
}
void ts4_vector_grow_append_882299A0(Vec *v, Item *where)
{
    unsigned n = 1;
    unsigned size = v->end - v->begin;
    const unsigned *mp = size < n ? &n : &size;
    unsigned newcap = size + *mp;
    Alloc *a = &v->alloc;
    Item *nb = 0;
    Item *d;
    if (newcap)
        nb = allocate(a, newcap);
    d = ucopy(v->begin, where, nb);
    ts4_if_call_seq_u32_off4_88229A78(v);
    v->begin = nb;
    v->end = d;
    v->cap = nb + newcap;
}
