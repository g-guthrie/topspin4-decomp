/* q5f1n_eng: 0x881EB7E8 (LTCG, no flags: the bucket modulo keeps its divide trap). With the global heap published: normalise a copy of the key, look its value up in
 * the owner's table at +0x14D0 and, when that value's word 1 is 1, unlink the key's node from the table and free it.
 * Returns whether the value qualified. Shape of the erase is the same as ts4_table_erase_key_881E4FC0
 * (q5s_eng_r10_table_erase.cpp). */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1n_te_uptr;
#else
typedef unsigned long q5f1n_te_uptr;
#endif

extern "C" {
extern long _InterlockedDecrement(volatile long *value);
}
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct Q5f1nTeOwnerObj;
struct Q5f1nTeRep;
struct Q5f1nTeRepOwner { virtual void v0(); virtual void v1(); virtual void release(Q5f1nTeRep *rep); };
struct Q5f1nTeRep { Q5f1nTeRepOwner *owner; int length; int capacity; volatile long refs; };

struct Q5f1nTeStr;
struct Q5f1nTeRawStr { char *p; };
extern "C" {
Q5f1nTeStr *fn_8818EB10(void *out, const Q5f1nTeStr *src);
void ts4_string_map_chars_8819BA08(Q5f1nTeStr *s);
}
struct Q5f1nTeStr {
    char *p;
    Q5f1nTeStr(const Q5f1nTeStr &o) { fn_8818EB10(this, &o); }
    ~Q5f1nTeStr()
    {
        Q5f1nTeRep *rep = (Q5f1nTeRep *)(p - 0x10);
        if (_InterlockedDecrement(&rep->refs) == 0)
            rep->owner->release(rep);
    }
};

struct Q5f1nTeNode { u32 key; u32 value; Q5f1nTeNode *next; u32 hash; };
struct Q5f1nTeTable { u8 pad[0x14]; Q5f1nTeNode **buckets; u32 f18; u32 bucket_count; };
struct Q5f1nTeOwner { u32 f00; u8 *base; };
struct Q5f1nTeValue { u32 f0; u32 kind; };

extern "C" {
extern void *lbl_88D41FC0;
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
Q5f1nTeNode *ts4_string_table_find_881FBA58(Q5f1nTeTable *table, Q5f1nTeStr *key, u32 *c, u32 *b, Q5f1nTeNode **prev);
void ts4_if_call_seq_u32_off0_881F0208(Q5f1nTeTable *table, Q5f1nTeNode *node);
/* consumes the key: the caller copy-constructs a temporary, the callee releases it */
Q5f1nTeValue *ts4_table_find_value_881EB5E8(Q5f1nTeOwner *self, Q5f1nTeStr *key);
}

struct Q5f1nTeHeapScope {
    u32 old;
    Q5f1nTeHeapScope() { old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5f1n_te_uptr)lbl_88D41FC0); }
    ~Q5f1nTeHeapScope() { ts4_thread_slot_word_exchange_88198CE0(old); }
};

extern "C" bool ts4_table_erase_if_single_881EB7E8(Q5f1nTeOwner *self, const Q5f1nTeStr *key)
{
    Q5f1nTeHeapScope scope;
    bool r = false;
    Q5f1nTeStr k(*key);
    ts4_string_map_chars_8819BA08(&k);
    Q5f1nTeValue *v;
    {
        Q5f1nTeRawStr arg;
        v = ts4_table_find_value_881EB5E8(self, fn_8818EB10(&arg, &k));
    }
    if (v != 0 && v->kind == 1) {
        Q5f1nTeTable *t = (Q5f1nTeTable *)(self->base + 0x14d0);
        Q5f1nTeNode *prev = 0;
        u32 b, c;
        Q5f1nTeNode *n = ts4_string_table_find_881FBA58(t, &k, &c, &b, &prev);
        if (n != 0) {
            if (prev == 0)
                t->buckets[n->hash % t->bucket_count] = n->next;
            else
                prev->next = n->next;
            ts4_if_call_seq_u32_off0_881F0208(t, n);
        }
        r = true;
    }
    return r;
}
