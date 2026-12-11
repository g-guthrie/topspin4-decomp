/* NEAR MISS 0x881EBA18 (size 0xd0 vs 0xdc): everything matches except the loop's FIRST test, which the target
 * materialises as a byte (lwz; subic; subfe; clrlwi 24; cmplwi; beq) while the latch is a direct cmplwi/bne.
 * Tried (LTCG /Oc, --auto-context): member bool valid(), bool/u8/int locals, if+do-while, goto, end-iterator ne(),
 * static/forceinline pointer helpers returning bool/u8/int -- all fold to the direct compare. */
/* q5f1n_eng: 0x881EBA18 (LTCG /Oc). With the global heap published, walk the owner's table at +0x1460 and erase every
 * entry whose value's word 1 is 1, then run the manager's slot-55 hook and put the previous heap word back.
 * The publish is a call; the restore is the same exchange expanded in line at the single exit. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1n_tp_uptr;
#else
typedef unsigned long q5f1n_tp_uptr;
#endif

struct Q5f1nTpValue { u32 f0; u32 kind; u32 f8; const char *name; };
struct Q5f1nTpNode { u32 key; Q5f1nTpValue *value; };
struct Q5f1nTpTable;
struct Q5f1nTpPos {
    Q5f1nTpTable *t;
    Q5f1nTpNode *n;
    bool valid() const { return n != 0; }
};
struct Q5f1nTpOwner { u32 f00; u8 *base; };
struct Q5f1nTpMgr;
struct Q5f1nTpMgrVt { void *s[55]; void (*f55)(Q5f1nTpMgr *self); };
struct Q5f1nTpMgr { const Q5f1nTpMgrVt *vt; };

extern "C" {
extern void *lbl_88D41FC0;
extern Q5f1nTpMgr *lbl_88D41F80;
extern u32 lbl_88D459B4;
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void *ts4_input_thread_slot_data_88883CD0(u32 off);
void ts4_htab_begin_881EE260(Q5f1nTpPos *r, Q5f1nTpTable *t);
void ts4_htab08_iter_next_881ED760(Q5f1nTpPos *it);
int ts4_string_table_erase_881EDF80(Q5f1nTpTable *t, const char **key_ptr);
}

static inline u32 *q5f1n_tp_slot_word(void)
{
    return (u32 *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
}

/* the body of ts4_thread_slot_word_exchange_88198CE0, result unused */
static inline void q5f1n_tp_restore(u32 v)
{
    u32 *p = q5f1n_tp_slot_word();
    if (v == 0) {
        v = *q5f1n_tp_slot_word();
        if (v == 0)
            v = (u32)-1;
    }
    *p = v;
}

extern "C" void fn_881EBA18(Q5f1nTpOwner *self)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5f1n_tp_uptr)lbl_88D41FC0);
    Q5f1nTpPos it;
    for (ts4_htab_begin_881EE260(&it, (Q5f1nTpTable *)(self->base + 0x1460)); it.valid(); ts4_htab08_iter_next_881ED760(&it)) {
        Q5f1nTpValue *v = it.n->value;
        if (v->kind == 1)
            ts4_string_table_erase_881EDF80((Q5f1nTpTable *)(self->base + 0x1460), &v->name);
    }
    lbl_88D41F80->vt->f55(lbl_88D41F80);
    q5f1n_tp_restore(old);
}
