/* Swing_DLL.xex 0x8816C098-0x8816C194: constructor of a large table object: clears the
 * leading flag byte, constructs 5 0x64-byte blocks (fn_8816BF58), 20 {a, b, u32 vector}
 * records, 25 vector pairs (ts4_vec_pair_init_8816C030) and 20 more {a, b, vector}
 * records; each inline record init zeroes the fields then runs the vector's clear().
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c (same volatile begin/end store
 * trick as q5s_nmo10_nm_vec_pair_init.c). */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif
typedef struct Q5sNmo10VtVec { u32 *first; u32 *last; u32 *cap; } Q5sNmo10VtVec;
typedef struct Q5sNmo10VtEl { u32 a; u32 b; Q5sNmo10VtVec v; } Q5sNmo10VtEl;
typedef struct Q5sNmo10VtB { char raw[0x64]; } Q5sNmo10VtB;
typedef struct Q5sNmo10VtC { u32 a; u32 b; Q5sNmo10VtVec v; u32 x; u32 y; } Q5sNmo10VtC;
typedef struct Q5sNmo10VtD { char raw[0x30]; } Q5sNmo10VtD;
typedef struct Q5sNmo10VtObj { unsigned char flag; char pad[3]; Q5sNmo10VtB b[5]; Q5sNmo10VtC c[20]; Q5sNmo10VtD d[25]; Q5sNmo10VtEl e[20]; } Q5sNmo10VtObj;
extern void fn_8816BF58(Q5sNmo10VtB *p);
extern void ts4_vec_pair_init_8816C030(Q5sNmo10VtD *p);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
INL u32 *q5s_nmo10_vt_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_vt_vinit(Q5sNmo10VtVec *v) { *(u32 *volatile *)&v->first = 0; *(u32 *volatile *)&v->last = 0; v->cap = 0; }
INL void q5s_nmo10_vt_vclear(Q5sNmo10VtVec *v) { v->last = q5s_nmo10_vt_copy(v->last, v->last, v->first); }
Q5sNmo10VtObj *ts4_vec_table_init_8816C098(Q5sNmo10VtObj *self)
{
    int i;
    self->flag = 0;
    {
        Q5sNmo10VtB *p = self->b;
        for (i = 4; i >= 0; i--) { fn_8816BF58(p); p++; }
    }
    {
        Q5sNmo10VtC *p = self->c;
        for (i = 19; i >= 0; i--) {
            p->a = 0; p->b = 0;
            q5s_nmo10_vt_vinit(&p->v);
            q5s_nmo10_vt_vclear(&p->v);
            p++;
        }
    }
    {
        Q5sNmo10VtD *p = self->d;
        for (i = 24; i >= 0; i--) { ts4_vec_pair_init_8816C030(p); p++; }
    }
    {
        Q5sNmo10VtEl *p = self->e;
        for (i = 19; i >= 0; i--) {
            p->a = 0; p->b = 0;
            q5s_nmo10_vt_vinit(&p->v);
            q5s_nmo10_vt_vclear(&p->v);
            p++;
        }
    }
    return self;
}
