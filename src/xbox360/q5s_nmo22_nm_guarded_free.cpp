/* nmo22: scalar deleting destructor (vtable 0x880E74B8 slot 1) of the object built by 0x881BDC50: run the
 * destructor body (0x881BDDB0), then, when (flags & 1), push the storage back on the node pool lbl_88C6C278
 * under the per-thread heap-scope guard (same guard as q5s_eng_r10_guarded_pool_alloc.cpp). Needs the r10
 * context units: without them the guard's lis/stb pair is scheduled the other way round. */
typedef unsigned char u8;
typedef unsigned int u32;

struct Q5sNmo22GfHeap { u8 pad[0x6c]; u32 slot_off; };
struct Q5sNmo22GfGuard;

extern "C" {
extern void *lbl_88D459B4;                 /* thread-slot key */
extern Q5sNmo22GfHeap *lbl_88D41FC0;        /* current heap */
struct Q5sNmo22GfNode { Q5sNmo22GfNode *next; };
struct Q5sNmo22GfBlock { Q5sNmo22GfNode *head; u8 pad[0xc]; Q5sNmo22GfHeap *heap; };
extern Q5sNmo22GfBlock lbl_88C6C278;       /* node pool: free-list head, heap at +0x10 */
void ts4_if_call_seq_u32_off6ec_881BDDB0(void *self);
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
void ts4_guard_dtor_881E3988(Q5sNmo22GfGuard *self);
}

struct Q5sNmo22GfGuard {
    Q5sNmo22GfHeap *heap;
    u8 saved;
    Q5sNmo22GfGuard(Q5sNmo22GfHeap *h)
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
    ~Q5sNmo22GfGuard() { ts4_guard_dtor_881E3988(this); }
};

static inline void q5s_nmo22_gf_block_free(Q5sNmo22GfBlock *b, void *p)
{
    Q5sNmo22GfGuard g(b->heap);
    if (p) {
        Q5sNmo22GfNode *n = (Q5sNmo22GfNode *)p;
        n->next = b->head;
        b->head = n;
    }
}
/* 0x881BDD20 */
extern "C" void *ts4_vdelete_slot1_881BDD20(void *self, u32 flags)
{
    ts4_if_call_seq_u32_off6ec_881BDDB0(self);
    if (flags & 1)
        q5s_nmo22_gf_block_free(&lbl_88C6C278, self);
    return self;
}
