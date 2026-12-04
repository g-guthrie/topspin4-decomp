/* q5s math: widen a record of float3 points into the same record with 16-byte vectors (w = 0). */
#include "vx1_vector.h"

typedef struct Q5sFrameWiden_F3 { float x, y, z; float pad; } Q5sFrameWiden_F3;
typedef union Q5sFrameWiden_V { __vector4 v; float f[4]; } Q5sFrameWiden_V;

/* source record (0xA0): three points, scalars, two more points, words and flags */
typedef struct Q5sFrameWiden_Src {
    Q5sFrameWiden_F3 p0, p1, p2;          /* +0x00 +0x10 +0x20 */
    float f30, f34, f38, f3c, f40;        /* +0x30 */
    unsigned int w44, w48;                /* +0x44 */
    float f4c, f50, f54;                  /* +0x4C */
    unsigned char b58;                    /* +0x58 */
    char pad_59[7];
    Q5sFrameWiden_F3 p3, p4;              /* +0x60 +0x70 */
    unsigned int w80, w84, w88, w8c;      /* +0x80 */
    float f90, f94;                       /* +0x90 */
    unsigned char b98, b99, b9a, b9b;     /* +0x98 */
} Q5sFrameWiden_Src;

typedef struct Q5sFrameWiden_Dst {
    __vector4 p0, p1, p2;                 /* +0x00 +0x10 +0x20 */
    float f30, f34, f38, f3c, f40;        /* +0x30 */
    unsigned int w44, w48;                /* +0x44 */
    float f4c, f50, f54;                  /* +0x4C */
    unsigned char b58;                    /* +0x58 */
    char pad_59[7];
    __vector4 p3, p4;                     /* +0x60 +0x70 */
    unsigned int w80, w84, w88, w8c;      /* +0x80 */
    float f90, f94;                       /* +0x90 */
    unsigned char b98, b99, b9a, b9b;     /* +0x98 */
} Q5sFrameWiden_Dst;

extern const float g_ts4_event_value;     /* 0.0f */

static __inline __vector4 q5s_frame_widen(const Q5sFrameWiden_F3 *p)
{
    Q5sFrameWiden_V u;
    u.f[0] = p->x;
    u.f[1] = p->y;
    u.f[2] = p->z;
    u.f[3] = g_ts4_event_value;
    return u.v;
}

/* 0x882720A8 */
void ts4_frame_widen_882720A8(Q5sFrameWiden_Dst *d, const Q5sFrameWiden_Src *s)
{
    d->p0 = q5s_frame_widen(&s->p0);
    d->p1 = q5s_frame_widen(&s->p1);
    d->p2 = q5s_frame_widen(&s->p2);
    d->f30 = s->f30;
    d->f34 = s->f34;
    d->f38 = s->f38;
    d->f3c = s->f3c;
    d->f40 = s->f40;
    d->w44 = s->w44;
    d->w48 = s->w48;
    d->f4c = s->f4c;
    d->f50 = s->f50;
    d->f54 = s->f54;
    d->b58 = s->b58;
    d->p3 = q5s_frame_widen(&s->p3);
    d->p4 = q5s_frame_widen(&s->p4);
    d->w80 = s->w80;
    d->w84 = s->w84;
    d->w88 = s->w88;
    d->w8c = s->w8c;
    d->f90 = s->f90;
    d->f94 = s->f94;
    d->b98 = s->b98;
    d->b99 = s->b99;
    d->b9a = s->b9a;
    d->b9b = s->b9b;
}
