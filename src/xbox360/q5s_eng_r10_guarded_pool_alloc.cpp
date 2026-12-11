/* eng r10: node-pool allocations made under the per-thread heap-scope guard. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5s_eng_gpa_uptr;
#else
typedef unsigned long q5s_eng_gpa_uptr;
#endif

struct Q5sEngGpaHeap { u8 pad[0x6c]; u32 slot_off; };
struct Q5sEngGpaGuard;

extern "C" {
extern void *lbl_88D459B4;                 /* thread-slot key */
extern Q5sEngGpaHeap *lbl_88D41FC0;        /* current heap */
extern u8 lbl_88C6C278[];                  /* pool block; heap pointer at +0x10 */
extern u8 lbl_88C6C28C[];                  /* pool */
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
void *ts4_node_pool_alloc_8818F1D8(void *pool);
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void ts4_guard_dtor_881E3988(Q5sEngGpaGuard *self);
}

struct Q5sEngGpaGuard {
    Q5sEngGpaHeap *heap;
    u8 saved;
    Q5sEngGpaGuard(Q5sEngGpaHeap *h)
    {
        heap = h;
        saved = 0;
        if (h != 0) {
            void *key = lbl_88D459B4;
            saved = 0;
            u8 *base = ts4_input_thread_slot_data_88883CD0(key) + 0x18;
            u8 *rec = h->slot_off + base;
            rec[1] = 0;
        }
    }
    ~Q5sEngGpaGuard() { ts4_guard_dtor_881E3988(this); }
};

struct Q5sEngGpaBlock { u8 pool[0x10]; Q5sEngGpaHeap *heap; };

/* 0x881BDBE0 */
extern "C" void *ts4_guarded_pool_alloc_881BDBE0(void)
{
    Q5sEngGpaBlock *b = (Q5sEngGpaBlock *)lbl_88C6C278;
    Q5sEngGpaGuard g(b->heap);
    return ts4_node_pool_alloc_8818F1D8(b);
}

/* 0x881BD7A8: the same from the second pool, with the current heap published in the thread slot meanwhile. */
extern "C" void *ts4_guarded_pool_alloc_in_heap_881BD7A8(void)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5s_eng_gpa_uptr)lbl_88D41FC0);
    void *r;
    {
        Q5sEngGpaGuard g(lbl_88D41FC0);
        r = ts4_node_pool_alloc_8818F1D8(lbl_88C6C28C);
    }
    ts4_thread_slot_word_exchange_88198CE0(old);
    return r;
}

struct Q5sEngGpaCtxInner { u8 pad[0x38]; u8 pool[4]; };
struct Q5sEngGpaCtx { u8 pad[0x34]; Q5sEngGpaCtxInner **inner; };
extern "C" Q5sEngGpaCtx *lbl_88D41FC4;

/* 0x881CB110: allocation from the pool of the active context. */
extern "C" void *ts4_guarded_ctx_pool_alloc_881CB110(void)
{
    Q5sEngGpaGuard g(lbl_88D41FC0);
    return ts4_node_pool_alloc_8818F1D8((*lbl_88D41FC4->inner)->pool);
}

struct Q5sEngGpaNode { Q5sEngGpaNode *next; Q5sEngGpaNode *prev; };
struct Q5sEngGpaList { Q5sEngGpaNode *head; Q5sEngGpaNode *tail; u32 count; };
struct Q5sEngGpaCtxInner4C { u8 pad[0x4c]; u8 pool[4]; };

/* 0x881CB220: allocate a link node in the current heap and append it to the list. */
extern "C" Q5sEngGpaNode *ts4_list_append_new_node_881CB220(Q5sEngGpaList *self)
{
    Q5sEngGpaNode *tail = self->tail;
    Q5sEngGpaNode *n;
    u32 old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5s_eng_gpa_uptr)lbl_88D41FC0);
    {
        Q5sEngGpaGuard g(lbl_88D41FC0);
        n = (Q5sEngGpaNode *)ts4_node_pool_alloc_8818F1D8(((Q5sEngGpaCtxInner4C *)*lbl_88D41FC4->inner)->pool);
    }
    ts4_thread_slot_word_exchange_88198CE0(old);
    n->prev = tail;
    n->next = 0;
    self->count++;
    if (self->tail)
        self->tail->next = n;
    else
        self->head = n;
    self->tail = n;
    return n;
}
