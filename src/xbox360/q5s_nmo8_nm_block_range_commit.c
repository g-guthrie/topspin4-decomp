/* Swing_DLL.xex 0x88589748 / 0x885897C8: block range allocation at index*64 in the block allocator, then mark the block
 * committed (state bits 0x30 -> 0x20) and commit the range. /O1 (plain, non-LTCG).
 * Lever: the offset in a named local (`unsigned int off = blk->index * 64;`) schedules the rotlwi between the
 * out-pointer addi's, as in the target (from drafts/me_88589748_nearmiss.c and me_885897C8_nearmiss.c, 3 off each). */
typedef struct Q5sNmo8BlkBlock { char p0[0x35]; unsigned char flags; unsigned short index; } Q5sNmo8BlkBlock;
extern int ts4_if_call_seq_fn_88589330_885896D8(void *ctx, unsigned int offset, unsigned int *a, unsigned int *b,
                                               unsigned int *c, unsigned int *d);
extern void fn_88585BA8(Q5sNmo8BlkBlock *blk, void *arg, unsigned int a);
extern void fn_88585B00(void *ctx, unsigned int b, unsigned int c, unsigned int d);

/* 0x88589748: allocate the block's range, then bind blk to arg, set state 0x20 and commit the range. */
int ts4_block_alloc_bind_commit_88589748(void *ctx, Q5sNmo8BlkBlock *blk, void *arg)
{
    unsigned int a, b, c, d;
    unsigned int off = blk->index * 64;
    int r = ts4_if_call_seq_fn_88589330_885896D8(ctx, off, &a, &b, &c, &d);
    if (r >= 0) {
        fn_88585BA8(blk, arg, a);
        blk->flags = (blk->flags & 0xCF) | 0x20;
        fn_88585B00(ctx, b, c, d);
    }
    return r;
}

/* 0x885897C8: if blk is not yet marked 0x20, allocate its range, set 0x20 and commit; else return 0. */
int ts4_block_alloc_commit_885897C8(void *ctx, Q5sNmo8BlkBlock *blk)
{
    unsigned int a, b, c, d;
    int r;
    if (blk->flags & 0x20)
        return 0;
    {
        unsigned int off = blk->index * 64;
        r = ts4_if_call_seq_fn_88589330_885896D8(ctx, off, &a, &b, &c, &d);
    }
    if (r >= 0) {
        blk->flags |= 0x20;
        fn_88585B00(ctx, b, c, d);
    }
    return r;
}
