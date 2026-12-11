/* Swing_DLL.xex 0x8816C030-0x8816C098: constructor of a two-element array of
 * {u32 a, u32 b, u32 vector}: zero every field, then the vector's inline clear()
 * (erase(begin,end) via the fn_88562DC0 copy helper); returns this.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. The volatile stores of the
 * vector begin/end stop MSVC forwarding the zeros into the clear (the target reloads). */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif
typedef struct Q5sNmo10CtVec { u32 *first; u32 *last; u32 *cap; } Q5sNmo10CtVec;
typedef struct Q5sNmo10CtEl { u32 a; u32 b; Q5sNmo10CtVec v; } Q5sNmo10CtEl;
typedef struct Q5sNmo10CtObj { Q5sNmo10CtEl e[2]; } Q5sNmo10CtObj;
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
INL u32 *q5s_nmo10_ct_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_ct_vinit(Q5sNmo10CtVec *v) { *(u32 *volatile *)&v->first = 0; *(u32 *volatile *)&v->last = 0; v->cap = 0; }
INL void q5s_nmo10_ct_vclear(Q5sNmo10CtVec *v) { v->last = q5s_nmo10_ct_copy(v->last, v->last, v->first); }
Q5sNmo10CtObj *ts4_vec_pair_init_8816C030(Q5sNmo10CtObj *self)
{
    Q5sNmo10CtEl *p = self->e;
    int i;
    for (i = 1; i >= 0; i--) {
        p->a = 0; p->b = 0;
        q5s_nmo10_ct_vinit(&p->v);
        q5s_nmo10_ct_vclear(&p->v);
        p++;
    }
    return self;
}
