/* /fp:precise keeps the accumulation order of the original loop. */
#include "analyser_inputs.h"

void fn_88178F60(Graph *g, Node *n)
{
    Inputs *in = (Inputs *)((char *)n + n->off);
    float *regs = g->regs;
    int dst = in->dst;
    int i;
    float acc = regs[slot(in, 0)];
    for (i = 1; i < in->count; ++i)
        acc = regs[slot(in, i)] + acc;
    regs[dst] = acc;
}

void fn_88179050(Graph *g, Node *n)
{
    Inputs *in = (Inputs *)((char *)n + n->off);
    float *regs = g->regs;
    int dst = in->dst;
    int i;
    float acc = regs[slot(in, 0)];
    for (i = 1; i < in->count; ++i)
        acc = regs[slot(in, i)] * acc;
    regs[dst] = acc;
}
