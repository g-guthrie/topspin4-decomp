/* nearmiss: ~90 lines off, same size 0x204 (no perm run); blocker: registry global register promotion.
 * Target loads lbl_88D45B20 into r30 BEFORE the loop and reloads it after the create() vcall and after the
 * push_back (the global is promoted over the loop); the candidate loads it into a volatile register inside the
 * `if (it)` body each iteration, which shifts every saved register (r29/r28 swapped, r30 reuse for the listener).
 * Smaller residues: target has `mr r3,r10` at the found exit of the inlined find (fac lives in r3 at the merge),
 * no `clrrwi` after the signed `cmpwi` test of item+8, and `stb flag7c` scheduled after the heap load/compare.
 * Tried (LTCG /Oc): registry passed as a parameter / read before `if (it)` / read directly in the inlined find;
 * item+8 as int, union, or pointer with an (int) cast; rel_get as early return, ternary, compute-then-override.
 * Context: the callee contexts fn_check_ltcg --auto-context prints MINUS d1_band1_offset_array_ptrs_8815E4D0.c
 * (with it the loop keeps `it` and the registry in volatile registers across the array-end call); with the pool
 * primer alone the item is reloaded from its stack slot after every call. */
/* q5f1r_ball: 0x888AE9F0. Build the group's items from a self-relative array of 8-byte {?, kind} entries: create
 * each item through the factory registered for its kind (lbl_88D45B20, default factory at +0x10), load it from the
 * entry (slot 4) and copy the group's flag +0xA9 to item+0x7C. Each item also gets a fresh 0x10-byte listener;
 * when the item's record (self-relative at item+8) is present the listener is bound to the record's {+0x64, +0x68}
 * pair (an empty +0x68 is first set to 0xAF6685C1), pointed at group+0x60 and handed (slot 12) to the group object
 * whose +0x34 equals *key. The item is appended to the vector at group+0x28. */
typedef unsigned char u8;
typedef unsigned int u32;

struct BallEntry { u32 w0; u32 kind; };
struct BallRelArr { int off; int count; };
struct BallRec { char pad[0x64]; u32 w64; u32 w68; };
struct BallRel { int off; };

struct BallListener {
    virtual void v00();
    virtual void v01();
    virtual void bind(u32 *a, u32 *b);
    u32 w4, w8;
    void *owner;
};
struct BallListenerRaw { void *vt; u32 w4; u32 w8; void *owner; };

struct BallItem {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void load(BallEntry *e);
    u32 w4;
    BallRel *rec;                                /* +0x08: tested as a signed word */
    char pad0c[0x70];
    u8 flag7c;                                   /* +0x7C */
};
struct BallFactory {
    virtual void v00();
    virtual BallItem *create();
    u32 key;
};
struct BallRegistry { BallFactory **b; BallFactory **e; int pad[2]; BallFactory *def; };

struct BallTarget {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void attach(BallListener *l);
};
struct BallItemVec { BallItem **b, **e, **c; };
struct BallGroup {
    char pad00[0x28];
    BallItemVec items;                           /* +0x28 */
    char pad34[0x2c];
    char anchor[0x49];                           /* +0x60 */
    u8 flag_a9;                                  /* +0xA9 */
};

extern "C" {
extern BallRegistry *lbl_88D45B20;
extern void *lbl_88D45B38;
extern char lbl_880DC604[];
BallEntry *ts4_offset_array_end8_8815E4D0(BallRelArr *a);
void *ts4_node_dispatch_default_88613350(void *heap, u32 size);
void *ts4_crt_nh_malloc_88565258(u32 size);
BallTarget *ts4_find_obj_by_field34_via_ptr_888AE900(BallGroup *self, u32 *key);
void ts4_u32_vec_push_back_881898E8(BallItemVec *v, BallItem **value);
}

#ifndef _MSC_VER
#define __forceinline inline
#endif

static __forceinline BallFactory *find_by_key(u32 k)
{
    BallFactory **e = lbl_88D45B20->e;
    BallFactory **i = lbl_88D45B20->b;
    for (; i != e; ++i) {
        if ((*i)->key == k)
            return *i;
    }
    return 0;
}
static inline BallFactory *find_or_default(u32 k)
{
    BallFactory *o = find_by_key(k);
    if (!o)
        return lbl_88D45B20->def;
    return o;
}
static inline void *game_alloc(u32 size)
{
    if (!lbl_88D45B38)
        return ts4_crt_nh_malloc_88565258(size);
    return ts4_node_dispatch_default_88613350(lbl_88D45B38, size);
}
static inline BallRec *rel_get(BallRel *p)
{
    BallRec *r = (BallRec *)((char *)p + p->off);
    if (p->off == -1)
        r = 0;
    return r;
}
static inline BallItem *create_item(u32 kind)
{
    BallFactory *fac = find_or_default(kind);
    if (fac == 0)
        return 0;
    return fac->create();
}
static inline BallEntry *arr_begin(BallRelArr *a)
{
    BallEntry *r = 0;
    if (a->off != -1)
        r = (BallEntry *)((char *)a + a->off);
    return r;
}

extern "C" void ts4_ball_group_build_items_888AE9F0(BallGroup *self, BallRelArr *arr, u32 *key)
{
    for (BallEntry *it = arr_begin(arr); it != ts4_offset_array_end8_8815E4D0(arr); ++it) {
        if (it) {
            BallItem *item = create_item(it->kind);
            if (item) {
                item->load(it);
                item->flag7c = self->flag_a9;
                BallListenerRaw *raw = (BallListenerRaw *)game_alloc(0x10);
                BallListener *l;
                if (raw) {
                    raw->vt = lbl_880DC604;
                    raw->w4 = 0;
                    raw->w8 = 0;
                    raw->owner = 0;
                    l = (BallListener *)raw;
                } else {
                    l = 0;
                }
                if ((int)item->rec != 0 && rel_get(item->rec) != 0) {
                    BallRec *rec = rel_get(item->rec);
                    if (rec->w68 == 0)
                        rec->w68 = 0xAF6685C1u;
                    l->bind(&rec->w64, &rec->w68);
                    l->owner = self->anchor;
                    BallTarget *t = ts4_find_obj_by_field34_via_ptr_888AE900(self, key);
                    if (t)
                        t->attach(l);
                }
                ts4_u32_vec_push_back_881898E8(&self->items, &item);
            }
        }
    }
}
