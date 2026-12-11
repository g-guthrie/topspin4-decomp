/* nmo2 2026-12-02: still 2 off on plain and LTCG+pp1 (/Oc; /O1 same). Same 2: tag stored last, pointer to the a parameter. Worse: field-wise copies (4), b before a (13), both triples through a Ts4Int3 *d = &blk->a pointer (17). */
/* nearmiss (q5s 2026-11-24): 2 off; tag store order; member Set stays 2, ctor 18 (mr r11,r3) */
/* near miss 886F3350 (2 off, /Oc plain: the tag store is scheduled after the a.x reload; target stores the tag first). */
/* Swing_DLL.xex 0x886F3350: stamp a block's tag and copy two by-value 3-int triples into it. */
typedef struct Ts4Int3 { int x, y, z; } Ts4Int3;
typedef struct Ts4TripleBlock { int pad0; unsigned int tag; char pad[0x34]; Ts4Int3 a; Ts4Int3 b; } Ts4TripleBlock;
void ts4_triple_block_set_886F3350(Ts4TripleBlock *blk, Ts4Int3 a, Ts4Int3 b)
{
    blk->tag = 0x29BFB37F;
    blk->a = a;
    blk->b = b;
}
