/* Swing_DLL.xex 0x88279D48: std::copy_backward (STLport random-access counted loop) over 0x30-byte records
 * {vec3, 16-byte 8-aligned POD, vec3}; returns the start of the destination. cl unrolls it by 4.
 * Codegen notes: the two vec3 members are assigned by a force-inlined member-wise helper (gives the +0x28
 * cursors); the middle member is a plain struct assignment (two ld/std, and it keeps the loops on
 * subic./bne: written as two u64 member assignments the loops become mtctr/bdnz).
 * Sister: q5f2c_math_rec24_copy.c. */
typedef unsigned long long u64;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1gVec3 { float x, y, z; } Q5f1gVec3;
typedef struct Q5f1gPair64 { u64 p, q; } Q5f1gPair64;
typedef struct Q5f1gRec30 {
    Q5f1gVec3 a;                                 /* +0x00 */
    Q5f1gPair64 m;                               /* +0x10 */
    Q5f1gVec3 b;                                 /* +0x20 */
} Q5f1gRec30;

static __forceinline void q5f1g_vec3_assign(Q5f1gVec3 *d, const Q5f1gVec3 *s)
{
    d->x = s->x; d->y = s->y; d->z = s->z;
}
Q5f1gRec30 *ts4_rec30_copy_backward_88279D48(Q5f1gRec30 *first, Q5f1gRec30 *last, Q5f1gRec30 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --result;
        --last;
        q5f1g_vec3_assign(&result->a, &last->a);
        result->m = last->m;
        q5f1g_vec3_assign(&result->b, &last->b);
    }
    return result;
}
