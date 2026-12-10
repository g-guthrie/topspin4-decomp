/* Swing_DLL.xex 0x881A9E98: std::copy_backward (STLport random-access counted loop) over 0x28-byte records of
 * ten floats, assigned member-wise; returns the start of the destination. cl unrolls it by 4.
 * Codegen note: the record splits as {3 floats, 7 floats}, each part assigned by its own force-inlined
 * helper; only the 3+7 split gives the target's tail-loop cursors (+0x14) (1, 2, 4, 5 and 6 are 21 off).
 * Sister: q5f2c_math_f10_copy.c (forward copy, 1+9 split). */
typedef struct Q5f1gF3 { float v[3]; } Q5f1gF3;
typedef struct Q5f1gF7 { float v[7]; } Q5f1gF7;
typedef struct Q5f1gF10 { Q5f1gF3 a; Q5f1gF7 b; } Q5f1gF10;
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void q5f1g_f3_assign(Q5f1gF3 *d, const Q5f1gF3 *s)
{
    d->v[0] = s->v[0]; d->v[1] = s->v[1]; d->v[2] = s->v[2];
}
static __forceinline void q5f1g_f7_assign(Q5f1gF7 *d, const Q5f1gF7 *s)
{
    d->v[0] = s->v[0]; d->v[1] = s->v[1]; d->v[2] = s->v[2]; d->v[3] = s->v[3];
    d->v[4] = s->v[4]; d->v[5] = s->v[5]; d->v[6] = s->v[6];
}
Q5f1gF10 *ts4_f10_copy_backward_881A9E98(Q5f1gF10 *first, Q5f1gF10 *last, Q5f1gF10 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --result;
        --last;
        q5f1g_f3_assign(&result->a, &last->a);
        q5f1g_f7_assign(&result->b, &last->b);
    }
    return result;
}
