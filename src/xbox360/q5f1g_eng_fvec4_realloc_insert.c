/* Swing_DLL.xex 0x88279550: std::vector<16-byte four-float item>::_M_insert_overflow (STLport _Insert_n grow
 * path) on the lbl_88D45B38 allocator (align 16): new capacity size + max(size, n), copy the head, place n
 * copies of *val, copy the tail, release the old block.
 * Codegen note: the item's copy constructor takes the four components by value (all four loads, then the
 * four stores). Sister: me_ts4_vector_realloc_insert_88266C70.c (VMX items). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1gFVec4 { float x, y, z, w; } Q5f1gFVec4;
typedef struct Q5f1gFVec4Vector { Q5f1gFVec4 *begin; Q5f1gFVec4 *end; Q5f1gFVec4 *cap; } Q5f1gFVec4Vector;
extern void *lbl_88D45B38;
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned size, unsigned align, void *owner);
void ts4_destroy_owned_object(void *p);

static __forceinline void q5f1g_fvec4_set(Q5f1gFVec4 *d, float x, float y, float z, float w)
{
    d->x = x; d->y = y; d->z = z; d->w = w;
}
static __forceinline void q5f1g_fvec4_construct(Q5f1gFVec4 *d, const Q5f1gFVec4 *s)
{
    q5f1g_fvec4_set(d, s->x, s->y, s->z, s->w);
}
static __forceinline Q5f1gFVec4 *q5f1g_fvec4_ucopy(Q5f1gFVec4 *first, Q5f1gFVec4 *last, Q5f1gFVec4 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) q5f1g_fvec4_construct(dest, first);
    return dest;
}
static __forceinline Q5f1gFVec4 *q5f1g_fvec4_ufill(Q5f1gFVec4 *dest, unsigned n, const Q5f1gFVec4 *val)
{
    for (; n; --n, ++dest)
        if (dest) q5f1g_fvec4_construct(dest, val);
    return dest;
}
void ts4_fvec4_vector_realloc_insert_88279550(Q5f1gFVec4Vector *v, Q5f1gFVec4 *where, const Q5f1gFVec4 *val, unsigned n)
{
    unsigned size = v->end - v->begin;
    unsigned newcap = size + *(size < n ? &n : &size);
    Q5f1gFVec4 *nb = 0;
    Q5f1gFVec4 *d;
    if (newcap)
        nb = (Q5f1gFVec4 *)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, newcap * 16, 16, &v->cap);
    d = q5f1g_fvec4_ucopy(v->begin, where, nb);
    if (n == 1) {
        if (d) q5f1g_fvec4_construct(d, val);
        d++;
    } else {
        d = q5f1g_fvec4_ufill(d, n, val);
    }
    d = q5f1g_fvec4_ucopy(where, v->end, d);
    ts4_destroy_owned_object(v->begin);
    v->begin = nb;
    v->end = d;
    v->cap = nb + newcap;
}
