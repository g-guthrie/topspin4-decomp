/* Swing_DLL.xex 0x888CD2B8: resize the 12-byte item vector at +0x14 to three zeroed items, then fill items
 * 0..2 from the source blocks at +4, +0xC and +0x14 through the owner (0x888BFD88).
 * Codegen note: inlined vector resize (cx21 shape); the fill value is initialised b, a, c to give the
 * target store order 0x54, 0x50, 0x58. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5_INL static __inline
#else
#define Q5_INL static inline
#endif
typedef struct T3 { u32 a, b, c; } T3;
typedef struct T3Vec { T3 *first; T3 *last; T3 *cap; } T3Vec;
typedef struct Self { u32 owner; char p4[0x10]; T3Vec v; } Self;
typedef struct Src { char p0[4]; char a[8]; char b[8]; char c[8]; } Src;
extern void ts4_triplevec_fill_insert_8817F9C8(T3Vec *v, T3 *where, u32 n, T3 *value);
typedef unsigned long ts4_word;
extern ts4_word ts4_call_seq_u32_off0_888BFD88(ts4_word owner, ts4_word src, ts4_word dst);
Q5_INL T3 *t3_copy(T3 *first, T3 *last, T3 *dest)
{
    int n = last - first;
    for (; n > 0; --n) { *dest = *first; ++dest; ++first; }
    return dest;
}
Q5_INL void t3_resize(T3Vec *v, u32 n)
{
    T3 zero;
    u32 size;
    zero.b = 0;
    zero.a = 0;
    zero.c = 0;
    size = v->last - v->first;
    if (n < size) {
        T3 *p = v->first + n;
        v->last = t3_copy(v->last, v->last, p);
    } else {
        ts4_triplevec_fill_insert_8817F9C8(v, v->last, n - size, &zero);
    }
}
void ts4_world_resize3_and_fill_888CD2B8(Self *self, Src *s)
{
    t3_resize(&self->v, 3);
    ts4_call_seq_u32_off0_888BFD88(self->owner, (ts4_word)s->a, (ts4_word)&self->v.first[0]);
    ts4_call_seq_u32_off0_888BFD88(self->owner, (ts4_word)s->b, (ts4_word)&self->v.first[1]);
    ts4_call_seq_u32_off0_888BFD88(self->owner, (ts4_word)s->c, (ts4_word)&self->v.first[2]);
}
