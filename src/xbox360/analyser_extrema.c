#include "analyser_inputs.h"

#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float a, float b) { return c >= 0 ? a : b; }
#endif
static const float zero = 0.0f;

/* Keep the subtraction and compare: ties select the new input for
 * MIN and the accumulator for MAX. */
void fn_88179140(Graph *g, Node *n)
{
    Inputs *in = (Inputs *)((char *)n + n->off);
    float *regs = g->regs;
    int dst = in->dst;
    int i;
    float acc = regs[slot(in, 0)];
    for (i = 1; i < in->count; ++i) {
        float v = regs[slot(in, i)];
        acc = __fself((acc - v) - zero, v, acc);
    }
    regs[dst] = acc;
}

void fn_881792E0(Graph *g, Node *n)
{
    Inputs *in = (Inputs *)((char *)n + n->off);
    float *regs = g->regs;
    int dst = in->dst;
    int i;
    float acc = regs[slot(in, 0)];
    for (i = 1; i < in->count; ++i) {
        float v = regs[slot(in, i)];
        acc = __fself((acc - v) - zero, acc, v);
    }
    regs[dst] = acc;
}
