/* Pooled list of ref-counted strings: free list +0x0, head +0x14, tail +0x18, count +0x1C;
 * node {next, pad, data}; the string rep header sits 0x10 bytes before data
 * (allocator +0x0, refs +0xC) (eng subsystem, Q5S round 3; list form as q5s_eng_pool_list_clear.c). */
typedef unsigned int u32;

extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct Ts4StrRep;
struct Ts4StrAllocator {
    virtual void slot0();
    virtual void slot1();
    virtual void Free(Ts4StrRep *rep);           /* +0x8 */
};

struct Ts4StrRep {
    Ts4StrAllocator *alloc;                      /* +0x0 */
    u32 pad_04[2];
    volatile long refs;                          /* +0xC */
    void Release()
    {
        if (_InterlockedDecrement(&refs) == 0)
            alloc->Free(this);
    }
};

struct Ts4StrPoolNode {
    Ts4StrPoolNode *next;                        /* +0x0 */
    u32 pad_04;
    char *data;                                  /* +0x8 */
};

struct Ts4StrPoolList {
    Ts4StrPoolNode *free_head;                   /* +0x0 */
    char pad_04[0x10];
    Ts4StrPoolNode *head;                        /* +0x14 */
    Ts4StrPoolNode *tail;                        /* +0x18 */
    u32 count;                                   /* +0x1C */
};

/* 0x881F0608: pop every node, release its string and push the node on the free list. */
extern "C" void ts4_str_pool_list_clear_881F0608(Ts4StrPoolList *l)
{
    while (l->count > 0) {
        Ts4StrPoolNode *n = l->head;
        l->head = l->head->next;
        ((Ts4StrRep *)(n->data - 0x10))->Release();
        n->next = l->free_head;
        l->free_head = n;
        l->count--;
    }
    l->head = 0;
    l->tail = 0;
}
