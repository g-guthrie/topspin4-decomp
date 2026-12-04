/* Fixed-size node pool: pop a node from the free list, refilling it with one block of count*size bytes
 * (allocator resolved lazily from the thread slot) when empty (cont, r8). */
typedef unsigned int u32;
typedef struct ContNodePool {
    void *free;        /* +0x00 */
    void *blocks;      /* +0x04 block chain */
    u32 size;          /* +0x08 node size */
    u32 count;         /* +0x0C nodes per block */
    u32 alloc;         /* +0x10 allocator id */
} ContNodePool;
extern u32 lbl_88D459B4;
void *ts4_input_thread_slot_data_88883CD0(u32 off);
u32 ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8(void);
char *ts4_call_seq_fn_88198CE0_8818A5E0(void *chain, u32 bytes, u32 alloc);

/* 0x8818F1D8 */
void *ts4_node_pool_alloc_8818F1D8(ContNodePool *p)
{
    void *r;
    if (p->free == 0) {
        char *base;
        char *q;
        if (p->alloc == 0) {
            int v = *(int *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
            p->alloc = (v == -1 || (u32)v == 0) ? ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8() : (u32)v;
        }
        base = ts4_call_seq_fn_88198CE0_8818A5E0(&p->blocks, p->count * p->size, p->alloc) + 8;
        q = base + p->count * p->size;
        do {
            q -= p->size;
            *(void **)q = p->free;
            p->free = q;
        } while (q != base);
    }
    r = p->free;
    p->free = *(void **)r;
    return r;
}
