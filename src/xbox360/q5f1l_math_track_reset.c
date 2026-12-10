/* Q5 F1l: Swing_DLL.xex 0x888711F8 (0x110): reset a sampled track: zero the three header floats, resize the
 * vector of 0x28-byte (10-float) samples at +0xC to the source sample count (+0x70) and zero every sample.
 * Match (plain /Oc): the sample is {float, 9-float rest} zeroed through nested __forceinline helpers, which gives
 * the second cursor (subi r11,r10,4 ... stfsu) in the element loop. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern const float g_ts4_event_value; /* 0.0f, pooled at 0x8814B440 */
typedef struct Q5f1lSampleRest { float g[9]; } Q5f1lSampleRest;
typedef struct Q5f1lSample { float f0; Q5f1lSampleRest r; } Q5f1lSample;
typedef struct Q5f1lSampleVec { Q5f1lSample *first, *last, *end; } Q5f1lSampleVec;
typedef struct Q5f1lTrack { float a, b, c; Q5f1lSampleVec v; } Q5f1lTrack;
typedef struct Q5f1lTrackSrc { char pad0[0x70]; u32 count; } Q5f1lTrackSrc;
Q5f1lSample *ts4_f10_copy_881AA340(Q5f1lSample *first, Q5f1lSample *last, Q5f1lSample *dst);
void ts4_f10vec_fill_insert_881A8318(Q5f1lSampleVec *v, Q5f1lSample *where, u32 n, const Q5f1lSample *val);
static __forceinline void q5f1l_rest_zero(Q5f1lSampleRest *p, float zero)
{
    p->g[0] = zero; p->g[1] = zero; p->g[2] = zero; p->g[3] = zero; p->g[4] = zero; p->g[5] = zero; p->g[6] = zero; p->g[7] = zero; p->g[8] = zero;
}
static __forceinline void q5f1l_sample_zero(Q5f1lSample *p, float zero)
{
    p->f0 = zero;
    q5f1l_rest_zero(&p->r, zero);
}
void ts4_track_reset_888711F8(Q5f1lTrack *t, const Q5f1lTrackSrc *src)
{
    float zero = g_ts4_event_value;
    Q5f1lSample s;
    Q5f1lSample *it, *e;
    Q5f1lSampleVec *v;
    u32 n, size;
    t->a = zero;
    t->b = zero;
    t->c = zero;
    n = src->count;
    q5f1l_sample_zero(&s, zero);
    v = &t->v;
    size = (u32)(v->last - v->first);
    if (n < size)
        v->last = ts4_f10_copy_881AA340(v->last, v->last, v->first + n);
    else
        ts4_f10vec_fill_insert_881A8318(v, v->last, n - size, &s);
    it = v->first;
    e = t->v.last;
    for (; it != e; it++)
        q5f1l_sample_zero(it, zero);
}
