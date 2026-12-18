#include "analyser_inputs.h"

#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float a, float b) { return c >= 0 ? a : b; }
#endif
static const float zero = 0.0f;

typedef struct { int a, b, t, dst; } Blend;

#ifdef _MSC_VER
static __forceinline
#else
static inline
#endif
float read_reg(Graph *g, int index)
{
    return g->regs[index];
}

static __inline float clamp_unit(float t)
{
    float a = __fself(t - zero, t, zero);
    return __fself((a - 1.0f) - zero, 1.0f, a);
}

void fn_881795F0(Graph *g, Node *n)
{
    Blend *in = (Blend *)((char *)n + n->off);
    float a = read_reg(g, in->a), b = read_reg(g, in->b), t = read_reg(g, in->t);
    /* Taking the delta's address preserves the fused multiply operand order. */
    float delta;
    float *out = &delta;
    *out = b - a;
    g->regs[in->dst] = a + clamp_unit(t) * delta;
}

void fn_88179698(Graph *g, Node *n)
{
    Blend *in = (Blend *)((char *)n + n->off);
    float a = read_reg(g, in->a), b = read_reg(g, in->b), t = read_reg(g, in->t);
    g->regs[in->dst] = clamp_unit((t - a) / (b - a));
}
