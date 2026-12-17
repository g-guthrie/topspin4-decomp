/* Swing 886A4978. Xbox LTCG /Oc with pp1_pool_primer.c.
 * The final writes at +0x150 use r9/r8 instead of r11/r10. */
#include "vx1_vector.h"

typedef unsigned char Byte;
typedef struct { Byte pad[12]; unsigned side; } RxSide;
typedef struct { Byte pad[0x5c]; void *target; } RxHost;
typedef struct {
    Byte pad00[0x8e0];
    __vector4 position;
    Byte pad8f0[0xc6c - 0x8f0];
    float lateral;
    Byte padc70[0xcf0 - 0xc70];
    float delay;
    Byte padcf4[0xfa5 - 0xcf4];
    Byte blocked;
    Byte padfa6[0xfba - 0xfa6];
    Byte enabled;
    Byte padfbb[5];
    Byte fc0, fc1;
} RxState;
typedef struct {
    Byte pad00[0x28];
    RxSide *side;
    Byte pad2c[0x48 - 0x2c];
    RxHost *host;
    Byte pad4c[12];
    void *timer;
    Byte pad5c[4];
    void *anim;
    Byte pad64[4];
    int arg;
    Byte pad6c[8];
    RxState *state;
    Byte pad78[0x3bc - 0x78];
    int counter;
} RxPlayer;

extern void ts4_call_with_range_endpoints_8869FCF0(void *, int);
extern void fn_8869D8D0(RxPlayer *);
extern void fn_88661B60(void *);
extern int fn_886C7DD8(void *, float);

static __inline int negative(float f)
{
    union { float f; unsigned short h[2]; unsigned bits; } d;
    d.f = f;
#ifdef _MSC_VER
    return d.h[0] >> 15;
#else
    return d.bits >> 31;
#endif
}

static __inline float local_x(__vector4 v) { return v.v[0]; }

void fn_886A4978(RxPlayer *p, Byte blocked)
{
    p->state->blocked = blocked;
    p->state->enabled = !blocked;
    ts4_call_with_range_endpoints_8869FCF0(p->host->target, p->arg);
    fn_8869D8D0(p);
    fn_88661B60(p->timer);
    if (!blocked) {
        RxState *s = p->state;
        float x = local_x(s->position);
        float y = s->lateral;
        Byte near = negative(-800.0f - x);
        int b = near && (p->side->side == 0xda554856u ? negative(y + 200.0f) : negative(200.0f - y));
        int a = near && (p->side->side == 0xda554856u ? negative(200.0f - y) : negative(y + 200.0f));
        if (((b & 255u) || (a & 255u)) && (Byte)fn_886C7DD8(p->anim, s->delay)) {
            s->fc0 = a;
            p->state->fc1 = b;
            p->counter = 40;
        }
    }
}
