/* eng r10: erase a key from one of the owner's chained hash tables, with the global heap published. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5s_eng_te_uptr;
#else
typedef unsigned long q5s_eng_te_uptr;
#endif

struct Q5sEngTeNode { u32 key; u32 value; Q5sEngTeNode *next; u32 hash; };
struct Q5sEngTeTable { u8 pad[0x14]; Q5sEngTeNode **buckets; u32 f18; u32 bucket_count; };
struct Q5sEngTeOwner { u32 f00; u8 *base; };

extern "C" {
extern void *lbl_88D41FC0;
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
Q5sEngTeNode *ts4_string_table_find_881FBA58(Q5sEngTeTable *table, void *key, u32 *c, u32 *b, Q5sEngTeNode **prev);
void ts4_if_call_seq_u32_off0_881F0208(Q5sEngTeTable *table, Q5sEngTeNode *node);
void ts4_if_call_seq_u32_off0_881F02C8(Q5sEngTeTable *table, Q5sEngTeNode *node);
}

struct Q5sEngTeHeapScope {
    u32 old;
    Q5sEngTeHeapScope() { old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5s_eng_te_uptr)lbl_88D41FC0); }
    ~Q5sEngTeHeapScope() { ts4_thread_slot_word_exchange_88198CE0(old); }
};

#define Q5S_ENG_TABLE_ERASE(name, off, free_node) \
extern "C" bool name(Q5sEngTeOwner *self, void *key) \
{ \
    Q5sEngTeHeapScope scope; \
    Q5sEngTeTable *t = (Q5sEngTeTable *)(self->base + off); \
    Q5sEngTeNode *prev = 0; \
    u32 b, c; \
    bool r; \
    Q5sEngTeNode *n = ts4_string_table_find_881FBA58(t, key, &c, &b, &prev); \
    if (n == 0) { \
        r = false; \
    } else { \
        if (prev == 0) \
            t->buckets[n->hash % t->bucket_count] = n->next; \
        else \
            prev->next = n->next; \
        free_node(t, n); \
        r = true; \
    } \
    return r; \
}

Q5S_ENG_TABLE_ERASE(ts4_table_erase_key_881E4FC0, 0x1428, ts4_if_call_seq_u32_off0_881F0208) /* 0x881E4FC0 */
Q5S_ENG_TABLE_ERASE(ts4_table_erase_key_881E5090, 0x13f0, ts4_if_call_seq_u32_off0_881F0208) /* 0x881E5090 */
Q5S_ENG_TABLE_ERASE(ts4_table_erase_key_881E5160, 0x1498, ts4_if_call_seq_u32_off0_881F02C8) /* 0x881E5160 */
