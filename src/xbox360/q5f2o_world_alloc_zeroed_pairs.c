/*
 * Swing_DLL.xex 0x88890860 (0x8c): allocates a 0x18-byte block of three zeroed pairs from the engine heap
 * and stores it at self+0x1C.  LTCG route, /Oc, contexts cx13_core_a.c + pp1_pool_primer.c.
 * The 12-byte by-value argument is never read; the target still homes it (`std r4,0x80(r1); std r5,0x88(r1)`).
 * A by-value copy of the argument into a local reproduces that: the copy is removed, the home spill stays.
 */
typedef unsigned int u32;
extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a, u32 b);
typedef struct W86Pair { u32 a; u32 b; } W86Pair;
typedef struct W86Block { W86Pair p[3]; } W86Block;
typedef struct W86Arg { u32 x, y, z; } W86Arg;
typedef struct W86Self { char pad[0x1c]; W86Block *block; } W86Self;

static void w86_pair_init(W86Pair *p) { p->b = 0; p->a = 0; }


void ts4_alloc_zeroed_pairs_88890860(W86Self *self, W86Arg unused)
{
    W86Block *b = (W86Block *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x18, 4, 0, 2);
    { W86Arg copy = unused; (void)copy; }
    if (b) {
        w86_pair_init(&b->p[0]);
        w86_pair_init(&b->p[1]);
        w86_pair_init(&b->p[2]);
    } else b = 0;
    self->block = b;
}
