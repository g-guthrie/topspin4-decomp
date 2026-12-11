/* 0x887FFDB0: copies the current pose buffers (three 64-byte-element arrays, two 12-byte, one 16-byte, three
 * scalars and one vec3) into the two saved sets at +0x44 and +0x6c, and the three matrix arrays into +0xa4. */
typedef unsigned int u32;
typedef struct Q5f2eVec3 { float x, y, z; } Q5f2eVec3;
typedef struct Q5f2ePoseSet {
    void *m0, *m1, *m2;      /* 64-byte elements */
    void *v0, *v1;           /* 12-byte elements */
    void *q;                 /* 16-byte elements */
    float *s0, *s1, *s2;
    Q5f2eVec3 *v;
} Q5f2ePoseSet;
typedef struct Q5f2ePoseSetB {  /* as Q5f2ePoseSet without m1 */
    void *m0, *m2;
    void *v0, *v1;
    void *q;
    float *s0, *s1, *s2;
    Q5f2eVec3 *v;
} Q5f2ePoseSetB;
typedef struct Q5f2ePose {
    char pad0[0x1c];
    Q5f2ePoseSet cur;        /* +0x1c */
    Q5f2ePoseSet a;          /* +0x44 */
    Q5f2ePoseSetB b;         /* +0x6c */
    char pad90[12];
    u32 count;               /* +0x9c */
    char padA0[4];
    void *c0, *c1, *c2;      /* +0xa4 */
} Q5f2ePose;
extern void *fn_8857ACB8(void *dst, const void *src, u32 n);   /* memcpy */

#ifdef _MSC_VER
#define Q5F2E_FI static __forceinline
#else
#define Q5F2E_FI static inline
#endif
Q5F2E_FI void q5f2e_vec3_copy(Q5f2eVec3 *d, const Q5f2eVec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void ts4_pose_save_sets_887FFDB0(Q5f2ePose *o)
{
    void *m0 = o->cur.m0;
    void *m1 = o->cur.m1;
    void *m2 = o->cur.m2;
    void *v0 = o->cur.v0;
    void *v1 = o->cur.v1;
    void *q = o->cur.q;
    fn_8857ACB8(o->a.m0, m0, o->count * 64);
    fn_8857ACB8(o->a.m1, m1, o->count * 64);
    fn_8857ACB8(o->a.m2, m2, o->count * 64);
    fn_8857ACB8(o->c0, m0, o->count * 64);
    fn_8857ACB8(o->c1, m1, o->count * 64);
    fn_8857ACB8(o->c2, m2, o->count * 64);
    fn_8857ACB8(o->b.m0, m0, o->count * 64);
    fn_8857ACB8(o->b.m2, m2, o->count * 64);
    fn_8857ACB8(o->a.v0, v0, o->count * 12);
    fn_8857ACB8(o->a.v1, v1, o->count * 12);
    fn_8857ACB8(o->a.q, q, o->count * 16);
    fn_8857ACB8(o->b.v0, v0, o->count * 12);
    fn_8857ACB8(o->b.v1, v1, o->count * 12);
    fn_8857ACB8(o->b.q, q, o->count * 16);
    *o->a.s0 = *o->cur.s0;
    *o->a.s1 = *o->cur.s1;
    *o->a.s2 = *o->cur.s2;
    q5f2e_vec3_copy(o->a.v, o->cur.v);
    *o->b.s0 = *o->cur.s0;
    *o->b.s1 = *o->cur.s1;
    *o->b.s2 = *o->cur.s2;
    q5f2e_vec3_copy(o->b.v, o->cur.v);
}
