/* Global 12-byte object pool at lbl_88C6D120 (initialised by 0x889D1E00): a critical
 * section at +4, slot size +0x24, backing range +0x28/+0x2C, free list +0x834, bytes in use +0x838
 * (eng subsystem, Q5S round 3). The release call is std::_Destroy_range with an empty allocator
 * passed by value: Ts4Alloc() gives the zeroed stack byte (stb 0; lbz r5). */
typedef unsigned int u32;

typedef struct Ts4PoolSlot { struct Ts4PoolSlot *next; } Ts4PoolSlot;

typedef struct Ts4SmallPool {
    void *vtable;
    char critical_section[0x20];                 /* +0x04 */
    u32 slot_size;                               /* +0x24 */
    int first;                                   /* +0x28 */
    int second;                                  /* +0x2C */
    char pad_030[0x834 - 0x30];
    struct Ts4PoolSlot *free_head;               /* +0x834 */
    u32 used;                                    /* +0x838 */
} Ts4SmallPool;

extern "C" Ts4SmallPool lbl_88C6D120;
extern "C" Ts4SmallPool lbl_88C6D960;

extern "C" void RtlEnterCriticalSection(void *section);
extern "C" void RtlLeaveCriticalSection(void *section);
struct Ts4Alloc {};
extern "C" void ts4_release_handle_range_8816B1C8(int first, int second, Ts4Alloc al);

#ifndef _MSC_VER
#define __forceinline inline
#endif


/* Free one object of `size` bytes into `pool` (std small-object pool free). */
static __forceinline void ts4_pool_free(Ts4SmallPool *pool, Ts4PoolSlot *p, u32 size)
{
    RtlEnterCriticalSection(pool->critical_section);
    if (pool->slot_size >= size) {
        Ts4PoolSlot *old = pool->free_head;
        pool->free_head = p;
        p->next = old;
    } else {
        Ts4PoolSlot *old = pool->free_head;
        Ts4PoolSlot *prev = p;
        u32 i;
        pool->free_head = p;
        for (i = 0; i < size / pool->slot_size; i++) {
            prev->next = p + i;
            prev = p + i;
        }
        prev->next = old;
    }
    pool->used -= size;
    if (pool->used == 0) {
        ts4_release_handle_range_8816B1C8(pool->first, pool->second, Ts4Alloc());
        pool->used = 0;
        pool->free_head = 0;
        pool->second = pool->first;
    }
    RtlLeaveCriticalSection(pool->critical_section);
}

/* 0x881A4F30: return a 12-byte object to pool lbl_88C6D120; slots smaller than the object are
 * chained one by one; when nothing is in use the backing range is released and the pool reset. */
extern "C" void ts4_pool12_free_881A4F30(Ts4PoolSlot *p)
{
    ts4_pool_free(&lbl_88C6D120, p, 12);
}

/* 0x8825D938: the same for 8-byte objects in pool lbl_88C6D960 (initialised by 0x889D1F60). */
extern "C" void ts4_pool8_free_8825D938(Ts4PoolSlot *p)
{
    ts4_pool_free(&lbl_88C6D960, p, 8);
}
