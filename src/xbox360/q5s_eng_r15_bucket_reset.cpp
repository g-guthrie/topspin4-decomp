/* eng r15: bucket table reset under the per-thread heap-scope guard. */
typedef unsigned char u8;
typedef unsigned int u32;

struct Q5sEngBktHeap { u8 pad[0x6c]; u32 slot_off; };
struct Q5sEngBktGuard;

extern "C" {
extern void *lbl_88D459B4;                 /* thread-slot key */
extern Q5sEngBktHeap *lbl_88D41FC0;        /* current heap */
extern u8 lbl_88C6C278[];                  /* pool block; heap pointer at +0x10 */
extern u8 lbl_88C6C28C[];                  /* pool */
void ts4_clear_bucket_table_8827B998(void *self);
void ts4_node_list_run_8818A530(void *list);
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
void *ts4_node_pool_alloc_8818F1D8(void *pool);
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void ts4_guard_dtor_881E3988(Q5sEngBktGuard *self);
}

struct Q5sEngBktGuard {
    Q5sEngBktHeap *heap;
    u8 saved;
    Q5sEngBktGuard(Q5sEngBktHeap *h)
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
    ~Q5sEngBktGuard() { ts4_guard_dtor_881E3988(this); }
};

struct Q5sEngBktTable { void *buckets; void *list; };

/* 0x8863F858 */
extern "C" void ts4_bucket_table_reset_8863F858(Q5sEngBktTable *self)
{
    Q5sEngBktGuard g(lbl_88D41FC0);
    ts4_clear_bucket_table_8827B998(self);
    ts4_node_list_run_8818A530(self->list);
    self->list = 0;
    self->buckets = 0;
}
