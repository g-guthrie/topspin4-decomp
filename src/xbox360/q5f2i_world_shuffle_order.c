#include "host_compat.h"
/* Swing_DLL.xex 0x888DB0A8 (world): collect the 16-byte items of the owner's self-relative array (+0x6B4)
 * whose id equals *key into a pointer vector (reserve 10), clearing the order field (+8) of the others;
 * then shuffle the vector (888C0528 as the generator), sort it (8817FF10) and number the items from 1 in
 * +8; finally free the vector buffer through the heap owner lookup.
 * Codegen notes: the walking pointer `cur` is a loop-carried local initialised from the begin pointer
 * before the guard (`it = cur + 1; cur = it;` at the bottom), the address-taken `it` is reloaded only after
 * push_back, and v.first/v.last are reloaded on the loop-exit edge. The non-empty test `srawi.; beq` needs
 * `(u32)(last - first) > 0`. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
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
u32 ts4_rng_global_below_888C0528(u32 n);
void ts4_sort_words_int4_8817FF10(Item **first, Item **last);
void ts4_world_shuffle_order_888DB0A8(Key *key, Owner *owner);
static __forceinline u32 vsize(Item **f, Item **l) { return l - f; }
TS4_UNUSED_HELPER static __forceinline unsigned char vempty(Item **f, Item **l) { return vsize(f, l) == 0; }
TS4_UNUSED_HELPER static __forceinline int isize(Item **f, Item **l) { return l - f; }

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
            u32 j = ts4_rng_global_below_888C0528((p - first) + 1);
            Item *t = *p;
            *p = first[j];
            first[j] = t;
        }
    }
}
void ts4_world_shuffle_order_888DB0A8(Key *key, Owner *owner)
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
    {
    Item *cur = rel_begin(&owner->items);
    it = cur;
    if (it != end) {
        do {
            if (cur->id == key->id) {
                ts4_u32_vec_push_back_881898E8(&v, &it);
                cur = it;
            } else {
                cur->order = 0;
            }
            it = cur + 1;
            cur = it;
        } while (it != end);
        last = v.last;
        first = v.first;
    }
    }
    if ((u32)(last - first) > 0) {
        Item **p;
        u32 n;
        shuffle(first, last);
        ts4_sort_words_int4_8817FF10(first, last);
        n = 1;
        for (p = first; p != last; ++p)
            (*p)->order = n++;
    }
    release(first);
}
