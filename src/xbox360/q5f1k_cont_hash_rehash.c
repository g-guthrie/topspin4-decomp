#include "host_compat.h"
/* Q5 F1k: intrusive hash table, rebuild into n buckets (n a power of two), 0x881DAA70 (cont; Swing_DLL.xex).
 * Sister of 0x881DAC88 with the bucket count as a parameter and the table fields at +0 / +0xC. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1k_uptr;
#else
typedef unsigned long q5f1k_uptr;
#endif
typedef struct Q5f1kHNode { struct Q5f1kHNode *next; struct Q5f1kHNode *prev; u32 hash; } Q5f1kHNode;
typedef struct Q5f1kHTab { Q5f1kHNode **buckets; u32 w4; u32 w8; int nbuckets; } Q5f1kHTab;
typedef struct Q5f1kHeap { u8 pad[0x6c]; u32 off; } Q5f1kHeap;
typedef struct Q5f1kAllocArgs { u32 tag; u32 flags; } Q5f1kAllocArgs;
struct Q5f1kHObj;
struct Q5f1kHVT { void *s[6]; void (*run)(struct Q5f1kHObj *self, void *n); };
struct Q5f1kHObj { struct Q5f1kHVT *vt; };
typedef void (*Q5f1kHCb)(int ev, void *n, int z, struct Q5f1kHObj *o);
extern Q5f1kHCb lbl_88D3E3AC;
extern Q5f1kHeap *lbl_88D41FC0;
extern u32 lbl_88D459B4;
u32 *ts4_input_thread_slot_data_88883CD0(u32 g);
void *ts4_thread_slot_word_exchange_88198CE0(void *v);
void *ts4_dispatch2_88199068(u32 zero, u32 size, Q5f1kAllocArgs *args);
struct Q5f1kHObj *ts4_handler_find_best_88198E08(void *n);

static __inline void q5f1k_heap_tag(Q5f1kHeap *h, u8 v)
{
    u32 *g = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
    u32 b = (u32)(q5f1k_uptr)(g + 6);
    u8 *q = (u8 *)(q5f1k_uptr)(h->off + b);
    q[1] = v;
}
static __inline void q5f1k_slot_restore(void *v)
{
    void **p = (void **)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
    if (v == 0) {
        v = *(void **)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
        if (v == 0)
            v = (void *)(q5f1k_uptr)-1;
    }
    *p = v;
}
static __inline void q5f1k_free(void *n)
{
    if (n) {
        struct Q5f1kHObj *o = ts4_handler_find_best_88198E08(n);
        if (o) {
            if (lbl_88D3E3AC) lbl_88D3E3AC(4, n, 0, o);
            o->vt->run(o, n);
            if (lbl_88D3E3AC) lbl_88D3E3AC(5, n, 0, o);
        }
    }
}
TS4_UNUSED_HELPER static __inline void q5f1k_link(Q5f1kHNode **nb, Q5f1kHNode *n, u32 k)
{
    Q5f1kHNode *head = nb[k];
    n->next = head;
    if (head) head->prev = n;
    n->prev = 0;
    nb[k] = n;
}
TS4_UNUSED_HELPER static __inline Q5f1kHNode **q5f1k_at(Q5f1kHTab *t, int i) { return &t->buckets[i]; }
TS4_UNUSED_HELPER static __inline Q5f1kHNode *q5f1k_head(Q5f1kHNode **b, int i) { return b[i]; }

void ts4_hash_rehash_881DAA70(Q5f1kHTab *self, u32 count)
{
    void *saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D41FC0);
    Q5f1kHeap *h = lbl_88D41FC0;
    Q5f1kAllocArgs args;
    Q5f1kHNode **nb;
    int i;
    u32 bytes;
    if (h) q5f1k_heap_tag(h, 0);
    bytes = count <= 0x3fffffff ? count * 4 : 0xffffffff;
    args.tag = 1000;
    args.flags = 0;
    nb = (Q5f1kHNode **)ts4_dispatch2_88199068(0, bytes, &args);
    for (i = 0; i < (int)count; i++) nb[i] = 0;
    for (i = 0; i < self->nbuckets; i++) {
        Q5f1kHNode *n = self->buckets[i];
        while (n) {
            Q5f1kHNode *next = n->next;
            u32 k = n->hash & (count - 1);
            Q5f1kHNode *head = nb[k];
            n->next = head;
            if (head) head->prev = n;
            n->prev = 0;
            nb[k] = n;
            n = next;
        }
    }
    q5f1k_free(self->buckets);
    self->nbuckets = count;
    self->buckets = nb;
    if (h) q5f1k_heap_tag(h, 0);
    q5f1k_slot_restore(saved);
}
