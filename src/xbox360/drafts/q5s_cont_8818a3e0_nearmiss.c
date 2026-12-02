/* nearmiss: 7 off; blocker: mullw operand order (count*size vs size*count, unaffected by source order) and the final free-list store is sunk after the vt->unlock load in the target (vt load hoisted in ours). A pointer local or __forceinline helper for the pool gives a 0xd4-byte body (addi r31,self,0x24); calling the matched 0x8818F1D8 does not inline.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_locked_node_pool_alloc_8818A3E0=0x8818A3E0 --context src/xbox360/pp1_pool_primer.c --flags /Oc */
/* Locked node pool: enter the critical section, pop a node from the free list, refilling it with one block of count*size bytes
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

typedef struct ContLockedPool ContLockedPool;
typedef struct ContLockedPoolVt {
    void *slot0;
    void *slot1;
    void (*unlock)(ContLockedPool *self);   /* +0x08 */
} ContLockedPoolVt;
struct ContLockedPool {
    ContLockedPoolVt *vt;      /* +0x00 */
    u32 pad04;
    char cs[0x1c];             /* +0x08 RTL_CRITICAL_SECTION */
    ContNodePool pool;         /* +0x24 */
};
void RtlEnterCriticalSection(void *cs);

/* 0x8818A3E0 */
void *ts4_locked_node_pool_alloc_8818A3E0(ContLockedPool *self)
{
    void *r;
    RtlEnterCriticalSection(self->cs);

        if (self->pool.free == 0) {
        char *base;
        char *q;
        if (self->pool.alloc == 0) {
            int v = *(int *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
            self->pool.alloc = (v == -1 || (u32)v == 0) ? ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8() : (u32)v;
        }
        base = ts4_call_seq_fn_88198CE0_8818A5E0(&self->pool.blocks, self->pool.size * self->pool.count, self->pool.alloc) + 8;
        q = base + self->pool.size * self->pool.count;
        do {
            q -= self->pool.size;
            *(void **)q = self->pool.free;
            self->pool.free = q;
        } while (q != base);
    }
    r = self->pool.free;
    self->pool.free = *(void **)r;
    self->vt->unlock(self);
    return r;
}
