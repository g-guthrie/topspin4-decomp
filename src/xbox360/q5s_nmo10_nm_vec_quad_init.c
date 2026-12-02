/* Swing_DLL.xex 0x8816C6B0-0x8816C788: constructor of an object with two leading words, four
 * {count, flag, float vector} records and a trailing vector: zero everything (each record's
 * vector runs its inline clear()), then size records 0-2 to 50/30/50 entries with flag 1 via
 * ts4_fvec_resize_88158B28.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c (volatile begin/end zero stores as in
 * q5s_nmo10_nm_vec_pair_init.c; per-record setup through an inline helper taking the record). */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif
typedef struct Q5sNmo10VqVec { u32 *first; u32 *last; u32 *cap; } Q5sNmo10VqVec;
typedef struct Q5sNmo10VqEl { u32 a; u32 b; Q5sNmo10VqVec v; } Q5sNmo10VqEl;
typedef struct Q5sNmo10VqObj { u32 a; u32 b; Q5sNmo10VqEl e[4]; Q5sNmo10VqVec w; } Q5sNmo10VqObj;
extern void ts4_fvec_resize_88158B28(Q5sNmo10VqVec *v, u32 n);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
INL u32 *q5s_nmo10_vq_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_vq_vinit(Q5sNmo10VqVec *v) { *(u32 *volatile *)&v->first = 0; *(u32 *volatile *)&v->last = 0; v->cap = 0; }
INL void q5s_nmo10_vq_vclear(Q5sNmo10VqVec *v) { v->last = q5s_nmo10_vq_copy(v->last, v->last, v->first); }
INL void q5s_nmo10_vq_elset(Q5sNmo10VqEl *p, u32 n)
{
    p->a = n; p->b = 1;
    ts4_fvec_resize_88158B28(&p->v, n);
}
Q5sNmo10VqObj *ts4_vec_quad_init_8816C6B0(Q5sNmo10VqObj *self)
{
    int i;
    self->a = 0; self->b = 0;
    {
        Q5sNmo10VqEl *p = self->e;
        for (i = 3; i >= 0; i--) {
            p->a = 0; p->b = 0;
            q5s_nmo10_vq_vinit(&p->v);
            q5s_nmo10_vq_vclear(&p->v);
            p++;
        }
    }
    self->w.first = 0; self->w.last = 0; self->w.cap = 0;
    q5s_nmo10_vq_elset(&self->e[0], 0x32);
    q5s_nmo10_vq_elset(&self->e[1], 0x1e);
    q5s_nmo10_vq_elset(&self->e[2], 0x32);
    return self;
}
