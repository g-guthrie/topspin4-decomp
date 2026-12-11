/* nearmiss: 2 off (perm not run; operand_order_pad 0-10 no flip); LTCG /Oc, contexts flags(/Ob1):q5s_cont_r8_thread_slot_exchange.c q5s_input_misc.c cl2_e.c q5f1k_cont_hash_rehash.c cw8_core_c.c pp1_pool_primer.c (plain: 4 off, adds the guard lis/stb order); blocker: bucket lwzx/stwx operand order, target (index, base), ours (base, index) - the open OP1 case with the base loaded straight off the parameter */
/* Q5 F1l: Swing_DLL.xex 0x881DAE78 (0x130): intern-table insert. Under the current-heap scope (thread slot word
 * published, per-thread guard) allocate a node of len + 0x14 bytes, fill {hash, len, refs = 1, text, NUL}, push it
 * at the head of its bucket and double the table when the count passes the bucket count. Returns the node. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1l_hi_uptr;
extern "C" void *memcpy(void *dst, const void *src, u32 n);
#else
typedef unsigned long q5f1l_hi_uptr;
#include <string.h>
#endif
struct Q5f1lHiHeap { u8 pad[0x6c]; u32 slot_off; };
struct Q5f1lHiGuard;
struct Q5f1lHiAllocArgs { u32 tag; u32 flags; };
struct Q5f1lHiNode { Q5f1lHiNode *next; Q5f1lHiNode *prev; u32 hash; u16 len; u16 refs; char text[1]; };
struct Q5f1lHiTab { Q5f1lHiNode **buckets; u32 w4; int count; int nbuckets; };
extern "C" {
extern void *lbl_88D459B4;                 /* thread-slot key */
extern Q5f1lHiHeap *lbl_88D41FC0;          /* current heap */
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void ts4_guard_dtor_881E3988(Q5f1lHiGuard *self);
void *ts4_dispatch2_88199068(u32 zero, u32 size, Q5f1lHiAllocArgs *args);
void ts4_hash_rehash_881DAA70(Q5f1lHiTab *t, int n);
}
struct Q5f1lHiGuard {
    Q5f1lHiHeap *heap;
    u8 saved;
    Q5f1lHiGuard(Q5f1lHiHeap *h)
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
    ~Q5f1lHiGuard() { ts4_guard_dtor_881E3988(this); }
};
extern "C" Q5f1lHiNode *ts4_intern_insert_881DAE78(Q5f1lHiTab *t, const char *text, u32 len, u32 hash)
{
    Q5f1lHiNode *n;
    u32 old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5f1l_hi_uptr)lbl_88D41FC0);
    {
        Q5f1lHiGuard g(lbl_88D41FC0);
        Q5f1lHiAllocArgs a;
        Q5f1lHiNode *head;
        u32 idx;
        a.tag = 0x3e8;
        a.flags = 0;
        n = (Q5f1lHiNode *)ts4_dispatch2_88199068(0, len + 0x14, &a);
        n->len = (u16)len;
        n->hash = hash;
        n->refs = 1;
        memcpy(n->text, text, len);
        n->text[len] = 0;
        idx = (t->nbuckets - 1) & hash;
        head = t->buckets[idx];
        n->next = head;
        if (head != 0)
            head->prev = n;
        n->prev = 0;
        t->buckets[idx] = n;
        t->count++;
        if (t->count > t->nbuckets && t->nbuckets <= 0x3FFFFFFF)
            ts4_hash_rehash_881DAA70(t, t->nbuckets * 2);
    }
    ts4_thread_slot_word_exchange_88198CE0(old);
    return n;
}
