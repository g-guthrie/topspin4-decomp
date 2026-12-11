/* Swing_DLL.xex 0x88280FB0: grow the global node pool at lbl_88C6D120 by one block. Resolves the pool's heap
 * on first use (+0x83c, from lbl_88D45B38 through 0x8860D250), allocates block_bytes (+0x20, align 4, owner =
 * the pool), appends the block to the block-pointer list (+0x2c), makes it the free-list head (+0x834) and
 * threads its 64 nodes (stride node_size, +0x24), the last one linking to the old head.
 * Codegen note: the link is stored and read back (`*p = next; p = *p;`); that form is what makes cl unroll the
 * 63-trip loop three times (li 0x15 / mtctr, node_size reloaded per store). With a `next` local stored and
 * then assigned to p the loop stays rolled (28 off) for every loop shape tried. */
typedef unsigned int u32;
typedef struct Q5f2cPool {
    char pad0[0x20];
    u32 block_bytes;    /* +0x20 */
    int node_size;      /* +0x24 */
    char pad28[4];
    void **block_end;   /* +0x2c */
    char pad30[0x804];
    void *free_head;    /* +0x834 */
    char pad838[4];
    void *heap;         /* +0x83c */
} Q5f2cPool;
extern Q5f2cPool lbl_88C6D120;
extern void *lbl_88D45B38;
extern void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
extern void *ts4_node_alloc_for_owner_88613570(void *heap, u32 size, u32 align, void *owner);

void ts4_global_pool_grow_88280FB0(void)
{
    Q5f2cPool *g = &lbl_88C6D120;
    char *block;
    void *old_free;
    void **p;
    int i;
    if (g->heap == 0)
        g->heap = lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0;
    block = (char *)ts4_node_alloc_for_owner_88613570(g->heap, g->block_bytes, 4, g);
    *g->block_end = block;
    g->block_end++;
    old_free = g->free_head;
    g->free_head = block;
    p = (void **)block;
    for (i = 1; i < 64; i++) {
        *p = block + g->node_size * i;
        p = (void **)*p;
    }
    *p = old_free;
}
