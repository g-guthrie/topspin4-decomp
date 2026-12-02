/* 0x881B3870: assign one relative-offset-array container to another. The object holds three
 * 0x14-byte entries (rel array of 64-byte elements plus two words), then a 0x30-byte block of two
 * 12-byte-element rel arrays (each plus one word) and one 16-byte-element rel array (plus one word).
 * The 64- and 12-byte array assigns stay calls; the 16-byte assign is inlined. Route: LTCG, /Oc;
 * the block assign must be force-inlined to keep its base registers (r28/r29). */
typedef unsigned int u32;
#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
#else
#include <string.h>
#endif
#ifdef _MSC_VER
#define Q5S_NMO18_RA_FORCEINLINE static __forceinline
#else
#define Q5S_NMO18_RA_FORCEINLINE static __inline
#endif
typedef struct Q5sNmo18RaArr { int data_off; u32 count; u32 capacity; } Q5sNmo18RaArr;
typedef struct Q5sNmo18RaA { Q5sNmo18RaArr arr; u32 x; u32 y; } Q5sNmo18RaA;
typedef struct Q5sNmo18RaC { Q5sNmo18RaArr arr; u32 x; } Q5sNmo18RaC;
typedef struct Q5sNmo18RaB { Q5sNmo18RaC c0; Q5sNmo18RaC c1; Q5sNmo18RaC d; } Q5sNmo18RaB;
typedef struct Q5sNmo18RaObj { Q5sNmo18RaA a[3]; Q5sNmo18RaB b; } Q5sNmo18RaObj;
extern void ts4_rel_array_assign_881B3B78(Q5sNmo18RaArr *dst, const Q5sNmo18RaArr *src);
extern void ts4_if_call_seq_u32_off4_881B3AE8(Q5sNmo18RaArr *dst, const Q5sNmo18RaArr *src);
static __inline void q5s_nmo18_ra_assign16(Q5sNmo18RaArr *dst, const Q5sNmo18RaArr *src)
{
    u32 n = src->count;
    if ((int)n > 0 && dst->data_off != -1 && src->data_off != -1 && dst->capacity >= n) {
        memcpy((char *)dst + dst->data_off, (const char *)src + src->data_off, n << 4);
        dst->count = dst->count < n ? n : dst->count;
    }
}
static __inline void q5s_nmo18_ra_a_assign(Q5sNmo18RaA *d, const Q5sNmo18RaA *s)
{
    ts4_rel_array_assign_881B3B78(&d->arr, &s->arr);
    d->x = s->x;
    d->y = s->y;
}
static __inline void q5s_nmo18_ra_c_assign(Q5sNmo18RaC *d, const Q5sNmo18RaC *s)
{
    ts4_if_call_seq_u32_off4_881B3AE8(&d->arr, &s->arr);
    d->x = s->x;
}
static __inline void q5s_nmo18_ra_d_assign(Q5sNmo18RaC *d, const Q5sNmo18RaC *s)
{
    q5s_nmo18_ra_assign16(&d->arr, &s->arr);
    d->x = s->x;
}
Q5S_NMO18_RA_FORCEINLINE void q5s_nmo18_ra_b_assign(Q5sNmo18RaB *d, const Q5sNmo18RaB *s)
{
    q5s_nmo18_ra_c_assign(&d->c0, &s->c0);
    q5s_nmo18_ra_c_assign(&d->c1, &s->c1);
    q5s_nmo18_ra_d_assign(&d->d, &s->d);
}
void ts4_ra_obj_assign_881B3870(Q5sNmo18RaObj *d, const Q5sNmo18RaObj *s)
{
    q5s_nmo18_ra_a_assign(&d->a[0], &s->a[0]);
    q5s_nmo18_ra_a_assign(&d->a[1], &s->a[1]);
    q5s_nmo18_ra_a_assign(&d->a[2], &s->a[2]);
    q5s_nmo18_ra_b_assign(&d->b, &s->b);
}
