typedef struct Q5f2cF9 { float v[9]; } Q5f2cF9;
typedef struct Q5f2cF10 { float a; Q5f2cF9 in; } Q5f2cF10;
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void q5f2c_f9_assign(Q5f2cF9 *d, const Q5f2cF9 *s)
{
    d->v[0] = s->v[0]; d->v[1] = s->v[1]; d->v[2] = s->v[2]; d->v[3] = s->v[3]; d->v[4] = s->v[4];
    d->v[5] = s->v[5]; d->v[6] = s->v[6]; d->v[7] = s->v[7]; d->v[8] = s->v[8];
}
static __forceinline void q5f2c_f10_assign(Q5f2cF10 *d, const Q5f2cF10 *s)
{
    d->a = s->a;
    q5f2c_f9_assign(&d->in, &s->in);
}
Q5f2cF10 *ts4_f10_copy_881AA340(Q5f2cF10 *first, Q5f2cF10 *last, Q5f2cF10 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        q5f2c_f10_assign(result, first);
        ++first;
        ++result;
    }
    return result;
}
