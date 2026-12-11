/* nearmiss: 102 off (size 0x1c4 vs 0x1ec); concrete blocker: the target keeps an unsimplified subic/subfe/clrlwi bool on the first-bucket scan result (same open pattern as 881FB550 in matching-tips), which also moves the scan's found-path out of line; every bool/iterator/do-while form tried folds it to cmplwi r31.
   check: tools/fn_check_ltcg.py <this> ts4_table_purge_8863F8D0=0x8863F8D0 --flags /Oc --include ts4_input_thread_slot_data_88883CD0 --include ts4_if_call_seq_fn_881FBE68_8827BF00 --include ts4_guard_dtor_881E3988 --context src/xbox360/q5s_input_misc.c --context flags(/Ob1):src/xbox360/fk2_001.c --context src/xbox360/cw8_core_c.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned char u8;
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Guarded { u8 pad[0x6c]; u32 slots; };
struct GuardRec { u8 pad; u8 flag; };
extern "C" u32 ts4_input_thread_slot_data_88883CD0(void *key);
extern "C" void *lbl_88D459B4;
extern "C" Guarded *lbl_88D41FC0;
struct Guard;
extern "C" void ts4_guard_dtor_881E3988(Guard *self);
struct Guard {
    Guarded *obj;
    u8 saved;
    Guard(Guarded *o)
    {
        obj = o;
        saved = 0;
        if (o != 0) {
            saved = 0;
            u32 off = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4) + 0x18;
            ((GuardRec *)(o->slots + off))->flag = 0;
        }
    }
    ~Guard() { ts4_guard_dtor_881E3988(this); }
};

struct Val { u32 pad; int kind; };
struct Node { u32 key; Val *val; Node *next; u32 hash; };
struct Table {
    u8 pad[0x14];
    Node **buckets;
    u32 count;
    u32 nbuckets;
    u8 pad20[0x14];
    int busy;
};
extern "C" Node *ts4_if_call_seq_fn_881FBE68_8827BF00(Table *t, Node *n);

struct Iter;
Node *tbl_begin(Table *t)
{
    Node *r = 0;
    if (t->count != 0) {
        for (u32 i = 0; i < t->nbuckets; ++i) {
            if (t->buckets[i] != 0) {
                r = t->buckets[i];
                break;
            }
        }
    }
    return r;
}

struct Iter {
    Node *node;
    Table *t;
    __forceinline bool advance()
    {
        if (node->next != 0) {
            node = node->next;
        } else {
            u32 nb = t->nbuckets;
            u32 i = node->hash % nb + 1;
            node = 0;
            while (i < nb) {
                if (t->buckets[i] != 0)
                    node = t->buckets[i];
                ++i;
                if (node != 0)
                    break;
            }
        }
        return node != 0;
    }
};

static inline void tbl_remove(Table *t, Node *n)
{
    u32 h = n->hash;
    u32 nb = t->nbuckets;
    Node **b = t->buckets;
    Node *prev;
    if (n == b[h % nb]) {
        prev = 0;
    } else {
        prev = b[h % nb];
        while (prev->next != n)
            prev = prev->next;
    }
    if (prev == 0)
        b[h % nb] = n->next;
    else
        prev->next = n->next;
    ts4_if_call_seq_fn_881FBE68_8827BF00(t, n);
}

extern "C" void ts4_table_purge_8863F8D0(Table *t)
{
    Guard g(lbl_88D41FC0);
    t->busy++;
    Iter it;
    it.t = t;
    it.node = tbl_begin(t);
    u8 has = 0 != it.node;
    if (has) do {
        Node *cur = it.node;
        it.advance();
        if (cur->val != 0 && cur->val->kind == 1)
            tbl_remove(t, cur);
    } while (it.node != 0);
    t->busy--;
}
