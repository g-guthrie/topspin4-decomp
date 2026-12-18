#ifndef TS4_ANALYSER_INPUTS_H
#define TS4_ANALYSER_INPUTS_H

/* Swing analyser node entry and its self-relative list of register indices.
 * Reduction nodes require at least one input. */
typedef struct { char pad[0x14]; float *regs; } Graph;
typedef struct { int off, count, capacity, dst; } Inputs;
typedef struct { int off; unsigned kind; } Node;

static __inline int slot(Inputs *in, int i)
{
    return *(int *)((char *)in + (in->off + i * 4));
}
#endif
