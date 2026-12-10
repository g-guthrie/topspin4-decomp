/* Swing_DLL.xex 0x88280E60: take one node from the global node pool at lbl_88C6D120 (eng). Under the pool's
 * critical section (+4): adds 0xC to the usage counter (+0x838), grows the pool by one block (0x88280FB0) when
 * the free list (+0x834) is empty, then unlinks and returns the free-list head.
 * Pool layout as in q5f2c_eng_global_pool_grow.c. The name stays fn_88280E60: generated sources call it so. */
typedef unsigned int u32;
typedef struct Q5f1iPoolNode { struct Q5f1iPoolNode *next; } Q5f1iPoolNode;
typedef struct Q5f1iPool {
    u32 pad0;
    char lock[0x830];          /* +0x004: critical section first */
    Q5f1iPoolNode *free_head;  /* +0x834 */
    u32 used;                  /* +0x838 */
    void *heap;                /* +0x83c */
} Q5f1iPool;
extern Q5f1iPool lbl_88C6D120;
extern void RtlEnterCriticalSection(void *cs);
extern void RtlLeaveCriticalSection(void *cs);
extern void ts4_global_pool_grow_88280FB0(void);

Q5f1iPoolNode *fn_88280E60(void)
{
    Q5f1iPool *g = &lbl_88C6D120;
    Q5f1iPoolNode *node;
    RtlEnterCriticalSection(g->lock);
    g->used += 0xc;
    if (g->free_head == 0)
        ts4_global_pool_grow_88280FB0();
    node = g->free_head;
    g->free_head = node->next;
    RtlLeaveCriticalSection(g->lock);
    return node;
}
