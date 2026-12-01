/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): clear routines of two string-holding lists (eng subsystem,
 * Q5S round 3; same string release as q5s_eng_strpool_clear.cpp). The string rep header sits 0x10 bytes
 * before the character data (allocator +0x0, refs +0xC).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_strlist_clear.json.
 *
 * 0x88204320 frees each node with the engine heap's inlined release (find the owning sub-heap, else the
 * fallback allocator at +0x24, else fn_885651F8 when there is no heap); the heap global is re-read per node.
 */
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

struct Ts4StrPool34Node {
    Ts4StrPool34Node *next;                        /* +0x0 */
    u32 pad_04[12];
    char *data;                                  /* +0x34 */
};

struct Ts4StrPool34List {
    Ts4StrPool34Node *free_head;                   /* +0x0 */
    char pad_04[0x10];
    Ts4StrPool34Node *head;                        /* +0x14 */
    Ts4StrPool34Node *tail;                        /* +0x18 */
    u32 count;                                   /* +0x1C */
};

/* Swing_DLL.xex 0x88204478: pop every node, release its string (+0x34) and push the node on the free list. */
extern "C" void ts4_strpool34_clear_88204478(Ts4StrPool34List *l)
{
    while (l->count > 0) {
        Ts4StrPool34Node *n = l->head;
        l->head = l->head->next;
        ((Ts4StrRep *)(n->data - 0x10))->Release();
        n->next = l->free_head;
        l->free_head = n;
        l->count--;
    }
    l->head = 0;
    l->tail = 0;
}

struct Ts4HeapRoot { char pad_00[0x24]; void *fallback; };
extern "C" Ts4HeapRoot *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Ts4HeapRoot *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);
extern "C" void fn_885651F8(void *p);

static inline void heap_free(void *p)
{
    Ts4HeapRoot *h = lbl_88D45B38;
    if (h) {
        void *r = ts4_find_range_owner_8860D360(h, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(h->fallback, p);
    } else {
        fn_885651F8(p);
    }
}

struct Ts4StrLNode { Ts4StrLNode *next; Ts4StrLNode *prev; char *data; };
struct Ts4StrLList { Ts4StrLNode *head; };

/* Swing_DLL.xex 0x88204320: free every node of a circular list with a sentinel, releasing its string
 * (+0x8), then re-link the sentinel. */
extern "C" void ts4_strlist_clear_88204320(Ts4StrLList *l)
{
    Ts4StrLNode *n = l->head->next;
    while (n != l->head) {
        Ts4StrLNode *cur = n;
        n = n->next;
        ((Ts4StrRep *)(cur->data - 0x10))->Release();
        heap_free(cur);
    }
    l->head->next = l->head;
    l->head->prev = l->head;
}
