/* Tree-map node allocation with value copy (_Buynode): allocate the node from the allocator's pool
 * (ts4_node_alloc_for_owner_88613570, owner = the allocator) and, when the value slot at +0x10 is non-null, copy-construct
 * the value pair into it.
 *
 * Swing_DLL.xex 0x88261610 (0x6C, 0x60-byte node, align 8: u64 key, mapped value copied by
 *                           fn_88261530)
 * Swing_DLL.xex 0x882401D0 (0x8C, 0x30-byte node, align 4: u32 key, then a three-word record whose
 *                           store-vector member is copied by fn_882294A0)
 *
 * Codegen notes: read the pool into a local before the call; passing al->pool directly moves the
 * `mr r30,r4` above the pool load. LTCG /Oc with context pp1_pool_primer.c. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned long long u64;
typedef struct Q5sNmo11BnAlloc { u32 pool; } Q5sNmo11BnAlloc;
typedef struct Q5sNmo11BnVal { u64 key; char mapped[0x48]; } Q5sNmo11BnVal;
typedef struct Q5sNmo11BnNode { void *left; void *parent; void *right; u32 w0c; Q5sNmo11BnVal val; } Q5sNmo11BnNode;
extern void *ts4_node_alloc_for_owner_88613570(u32 pool, u32 size, u32 align, void *owner);
extern void fn_88261530(void *dst, const void *src);

Q5sNmo11BnNode *ts4_map_buynode_88261610(Q5sNmo11BnAlloc *al, const Q5sNmo11BnVal *v)
{
    u32 pool = al->pool;
    Q5sNmo11BnNode *n = (Q5sNmo11BnNode *)ts4_node_alloc_for_owner_88613570(pool, 0x60, 8, al);
    Q5sNmo11BnVal *p = &n->val;
    if (p != 0) {
        p->key = v->key;
        fn_88261530(p->mapped, v->mapped);
    }
    return n;
}

typedef struct Q5sNmo11BmSub { u32 a; u32 b; u32 c; char vec[0x10]; } Q5sNmo11BmSub;
typedef struct Q5sNmo11BmVal { u32 key; Q5sNmo11BmSub sub; } Q5sNmo11BmVal;
typedef struct Q5sNmo11BmNode { void *left; void *parent; void *right; u32 w0c; Q5sNmo11BmVal val; } Q5sNmo11BmNode;
extern void fn_882294A0(void *dst, const void *src);

static __forceinline void q5s_nmo11_bm_sub_copy(Q5sNmo11BmSub *d, const Q5sNmo11BmSub *s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    fn_882294A0(d->vec, s->vec);
}

Q5sNmo11BmNode *ts4_map_buynode_882401D0(Q5sNmo11BnAlloc *al, const Q5sNmo11BmVal *v)
{
    u32 pool = al->pool;
    Q5sNmo11BmNode *n = (Q5sNmo11BmNode *)ts4_node_alloc_for_owner_88613570(pool, 0x30, 4, al);
    Q5sNmo11BmVal *p = &n->val;
    if (p != 0) {
        p->key = v->key;
        q5s_nmo11_bm_sub_copy(&p->sub, &v->sub);
    }
    return n;
}
