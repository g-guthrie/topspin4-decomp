/* nearmiss: 35 off by count, 2 real points (no perm run), plain route:
 *  1. the original keeps the begin pointer in r9 and copies it (`mr r11,r9`) into the walking register
 *     before the guard compare; here the copy is coalesced (r9/r10/r11 are renamed from +0x50 on);
 *  2. the non-empty test is `srawi. r10,r11,2; beq` in the original, here `clrrwi r10,r11,2; cmpwi; beq`
 *     (every size spelling tried gives the mask form).
 * The original reloads the address-taken iterator only right after the push_back call and the vector
 * first/last only on the loop-exit edge. The natural `for (...; ++it)` body with v.first/v.last read after
 * the loop reloads at the merge points instead (95 off), so the reloads are written out below (`cur`
 * copy, reload inside the guard). LTCG with the push_back body visible removes the reload entirely.
 * Swing_DLL.xex 0x888DB0A8 (world): collect the 16-byte items of the owner's self-relative array (+0x6B4)
 * whose id equals *key into a pointer vector (reserve 10), clearing the order field (+8) of the others;
 * then shuffle the vector (888C0528 as the generator), sort it (8817FF10) and number the items from 1 in
 * +8; finally free the vector buffer through the heap owner lookup. */
typedef unsigned int u32;
typedef struct Item { u32 id; u32 f4; u32 order; u32 fc; } Item;
typedef struct Vec { Item **first; Item **last; Item **end; } Vec;
typedef struct Rel { int off; int count; } Rel;
typedef struct Owner { char p0[0x6b4]; Rel items; } Owner;
typedef struct Key { u32 id; } Key;
typedef struct Heap { char p0[0x24]; void *dflt; } Heap;
extern Heap *lbl_88D45B38;
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned int size, unsigned int align, void *owner);
void ts4_destroy_owned_object(void *obj);
void *ts4_find_range_owner_8860D360(Heap *g, void *blk);
void ts4_node_visit_8860DBC8(void *owner, void *blk);
void fn_885651F8(void *p);
void ts4_u32_vec_push_back_881898E8(Vec *v, Item **value);
u32 fn_888C0528(u32 n);
void fn_8817FF10(Item **first, Item **last);
void fn_888DB0A8(Key *key, Owner *owner);
static __forceinline u32 vsize(Item **f, Item **l) { return l - f; }
static __forceinline unsigned char vempty(Item **f, Item **l) { return vsize(f, l) == 0; }
static __forceinline int isize(Item **f, Item **l) { return l - f; }

static __forceinline Item **allocate(Vec *v, unsigned int n)
{
    return (Item **)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, n * sizeof(Item *), 4, &v->end);
}
static __forceinline void reserve(Vec *v, unsigned int n)
{
    Item **first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        Item **last = v->last;
        int size = last - first;
        if (first != 0) {
            Item **buffer = allocate(v, n);
            Item **src = first;
            Item **dest = buffer;
            for (; src != last; ++src) {
                if (dest) *dest = *src;
                ++dest;
            }
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = allocate(v, n);
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
static __forceinline void release(void *blk)
{
    if (blk) {
        Heap *o = lbl_88D45B38;
        if (o) {
            void *own = ts4_find_range_owner_8860D360(o, blk);
            if (own) ts4_node_visit_8860DBC8(own, blk);
            else ts4_node_visit_8860DBC8(o->dflt, blk);
        } else {
            fn_885651F8(blk);
        }
    }
}
static __forceinline Item *rel_begin(Rel *r) { Item *p = 0; if (r->off != -1) p = (Item *)((char *)r + r->off); return p; }
static __forceinline Item *rel_end(Rel *r) { Item *p = 0; if (r->off != -1) p = (Item *)((char *)r + (r->count * 16 + r->off)); return p; }
static __forceinline void shuffle(Item **first, Item **last)
{
    if (first != last) {
        Item **p;
        for (p = first + 1; p != last; ++p) {
            u32 j = fn_888C0528((p - first) + 1);
            Item *t = *p;
            *p = first[j];
            first[j] = t;
        }
    }
}
void fn_888DB0A8(Key *key, Owner *owner)
{
    Vec v;
    Item *it;
    Item *end;
    Item **first;
    Item **last;
    v.first = 0;
    v.last = 0;
    v.end = 0;
    reserve(&v, 10);
    first = v.first;
    last = v.last;
    end = rel_end(&owner->items);
    it = rel_begin(&owner->items);
    if (it != end) {
        do {
            Item *cur = it;
            if (cur->id == key->id) {
                ts4_u32_vec_push_back_881898E8(&v, &it);
                cur = it;
            } else {
                cur->order = 0;
            }
            it = cur + 1;
        } while (it != end);
        last = v.last;
        first = v.first;
    }
    if ((u32)(last - first) != 0) {
        Item **p;
        u32 n;
        shuffle(first, last);
        fn_8817FF10(first, last);
        n = 1;
        for (p = first; p != last; ++p)
            (*p)->order = n++;
    }
    release(first);
}
