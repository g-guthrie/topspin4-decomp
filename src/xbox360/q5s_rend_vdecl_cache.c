/* Renderer: 0x887312A8 is the vertex-declaration cache lookup used by the declaration builders
 * (0x88224728 and its copies call it on display +0x24 -> +0x84). The cache is a vector of 20-byte entries:
 * the element vector (12-byte vertex elements) and the D3D declaration created from it. The key is compared
 * with every entry (ts4_rec12_vec_equal_886EDC28); a hit returns its index. On a miss the D3D declaration is
 * created from the key's elements (0x88291068), stored in the key, the key is appended and the new index
 * (the old count) is returned.
 * LTCG route, /Oc, context flags(/Ob1):cx44_b.c: with the body of the compare visible the compiler knows it
 * writes nothing, so the cache's begin pointer is loaded once while the loop keeps the offset-plus-base
 * form (a local copy of begin gives a strength-reduced pointer instead). */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;

/* Engine vector: {begin, end, allocator word, capacity end}. */
typedef struct Ts4RendElemVec { void *begin, *end; u32 ctx; void *cap; } Ts4RendElemVec;
typedef struct Ts4RendVdeclEntry {
    Ts4RendElemVec elems;       /* +0x00 V 887312A8 */
    void *decl;                 /* +0x10 V 887312A8: D3D vertex declaration */
} Ts4RendVdeclEntry;
typedef struct Ts4RendVdeclCache {
    Ts4RendVdeclEntry *begin;   /* +0x00 V 887312A8 */
    Ts4RendVdeclEntry *end;     /* +0x04 V 887312A8 */
    u32 ctx;
    Ts4RendVdeclEntry *cap;     /* +0x0C V 887312A8 */
} Ts4RendVdeclCache;

extern u8 ts4_rec12_vec_equal_886EDC28(Ts4RendVdeclEntry *a, Ts4RendVdeclEntry *b);
extern void *fn_88291068(void *elems);                                  /* D3D: create vertex declaration */
extern void fn_88162768(Ts4RendElemVec *dst, const Ts4RendElemVec *src);   /* element vector copy constructor */
extern void ts4_vector_realloc_insert_88226458(Ts4RendVdeclCache *v, Ts4RendVdeclEntry *at,
                                               const Ts4RendVdeclEntry *x, u32 n, u32 flag);

TS4_REND_FI void ts4_rend_vdecl_entry_copy(Ts4RendVdeclEntry *d, const Ts4RendVdeclEntry *s)
{
    fn_88162768(&d->elems, &s->elems);
    d->decl = s->decl;
}

TS4_REND_FI void ts4_rend_vdecl_cache_push(Ts4RendVdeclCache *v, const Ts4RendVdeclEntry *x)
{
    Ts4RendVdeclEntry *p = v->end;
    if (p != v->cap) {
        if (p)
            ts4_rend_vdecl_entry_copy(p, x);
        v->end++;
    } else {
        ts4_vector_realloc_insert_88226458(v, p, x, 1, 1);
    }
}

u32 ts4_rend_vdecl_cache_find_or_add_887312A8(Ts4RendVdeclCache *v, Ts4RendVdeclEntry *key)
{
    u32 n = (u32)(v->end - v->begin);
    u32 i;
    for (i = 0; i < n; ++i)
        if (ts4_rec12_vec_equal_886EDC28(key, &v->begin[i]))
            return i;
    if (i == n) {
        key->decl = fn_88291068(key->elems.begin);
        ts4_rend_vdecl_cache_push(v, key);
    }
    return n;
}
