/* nearmiss: 4 off; only the order of the four hoisted address lis/addi (lbl_88D429F0/lbl_88D49304 and lbl_88D45B10/lbl_88D45B38) is reversed. Insensitive to declaration order, context set/order, loop form, C vs C++, file-static singleton. Same open lis-order family as 88888C80 and 88720B70 (matching-tips); retry when that family is solved. */
/* Free every node of a singly linked list back to the pooled allocator (message-pool service
 * pattern of fam3_msg_dtor.cpp, registry dispatch of d2e_registry_dispatch_888860A0.c)
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
typedef __SIZE_TYPE__ ts4_size_t;
#else
typedef unsigned int ts4_size_t;
#endif

struct Ts4BumpPool2 {
    char storage[0x400];
    char *cursor;                                /* +0x400 next free byte */
    int remaining;                               /* +0x404 bytes left */
};

extern "C" {
extern Ts4BumpPool2 lbl_88D429F0;
extern char lbl_88D49304[];                      /* service vtable */
extern void *lbl_88D45B10;                       /* message-pool service singleton */
void ts4_registry_dispatch_888860A0(void *key);
}

inline void *operator new(ts4_size_t, Ts4BumpPool2 &pool)
{
    char *block = pool.cursor;
    pool.cursor = block + 8;
    pool.remaining -= 8;
    return block;
}

struct Ts4PoolService2 {
    void *vtbl;
    Ts4PoolService2() { vtbl = lbl_88D49304; }
};

static __forceinline Ts4PoolService2 *ts4_pool_service_get(void)
{
    Ts4PoolService2 *service = (Ts4PoolService2 *)lbl_88D45B10;
    if (!service) {
        service = new (lbl_88D429F0) Ts4PoolService2;
        lbl_88D45B10 = service;
    }
    return service;
}

struct Ts4PooledNode {
    u32 value;
    Ts4PooledNode *next;                         /* +0x4 */
};

struct Ts4PooledList {
    u32 a;                                       /* +0x0 */
    Ts4PooledNode *head;                         /* +0x4 */
    u32 b;                                       /* +0x8 */
};

/* 0x88278560: free all nodes and clear the list header. */
extern "C" void ts4_pooled_list_free_88278560(Ts4PooledList *l)
{
    Ts4PooledNode *n = l->head;
    while (n) {
        Ts4PooledNode *next = n->next;
        ts4_pool_service_get();
        ts4_registry_dispatch_888860A0(n);
        n = next;
    }
    l->a = 0;
    l->b = 0;
    l->head = 0;
}
