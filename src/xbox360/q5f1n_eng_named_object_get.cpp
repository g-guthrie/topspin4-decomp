/* q5f1n_eng: 0x881EB668 (LTCG /Oc). Get the object registered under a name in the owner's table at +0x14D0, creating
 * it through the owner's factory when it is missing. An existing entry whose stored name differs only in case is
 * renamed to the requested spelling. A new object that fails to load is reported, destroyed and freed (returns 0);
 * otherwise it is added to the table with the global heap published. The name is taken by value. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1n_no_uptr;
#else
typedef unsigned long q5f1n_no_uptr;
#endif

struct Q5f1nNoStr;
struct Q5f1nNoRawStr { char *p; };
extern "C" {
Q5f1nNoStr *fn_8818EB10(Q5f1nNoStr *out, const Q5f1nNoStr *src);
void ts4_call_seq_u32_off0_8819AD80(void *s);
void ts4_string_map_chars_8819BA08(Q5f1nNoStr *s);
}
struct Q5f1nNoStr {
    char *p;
    Q5f1nNoStr(const Q5f1nNoStr &o) { fn_8818EB10(this, &o); }
    ~Q5f1nNoStr() { ts4_call_seq_u32_off0_8819AD80(this); }
};

struct Q5f1nNoObj;
struct Q5f1nNoObjVt {
    void *s0;
    void (*destroy)(Q5f1nNoObj *self, int flags);
    void *s2[6];
    bool (*load)(Q5f1nNoObj *self, const Q5f1nNoStr *name);
};
struct Q5f1nNoObj { const Q5f1nNoObjVt *vt; u32 f4; u32 f8; Q5f1nNoStr name; };

struct Q5f1nNoNode { u32 key; Q5f1nNoObj *value; };
struct Q5f1nNoTable;
struct Q5f1nNoFactory { u8 pad[0x10]; Q5f1nNoObj *(*create)(void); };
struct Q5f1nNoKind { u32 f0; u32 f4; Q5f1nNoFactory *factory; };
struct Q5f1nNoOwner { u32 f00; u8 *base; u8 pad8[0x8c]; Q5f1nNoKind *kind; };

extern "C" {
extern void *lbl_88D41FC0;
extern const char lbl_880E90C8[];
extern const char lbl_880E81C8[];
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
Q5f1nNoNode *ts4_string_table_find_881FBA58(Q5f1nNoTable *table, Q5f1nNoStr *key, u32 *c, u32 *b, u32 *a);
bool ts4_if_call_seq_u32_off0_881ED4C8(const Q5f1nNoStr *a, const Q5f1nNoStr *b);
void ts4_if_call_seq_u32_off0_8819B0C8(Q5f1nNoStr *dst, const Q5f1nNoStr *src);
/* concatenations into a caller-provided slot; the caller releases the result */
Q5f1nNoRawStr *ts4_loop_get_u32_off0_881C2190(Q5f1nNoRawStr *out, const char *a, const Q5f1nNoStr *b);
Q5f1nNoRawStr *ts4_loop_get_u32_off0_881977B0(Q5f1nNoRawStr *out, const Q5f1nNoRawStr *a, const char *b);
void ts4_log_format_881E4EC0(const char *fmt, ...);
void ts4_handler_run_node_881992A8(u32 zero, void *p);
Q5f1nNoObj **ts4_htable_find_or_add_881EE128(Q5f1nNoTable *t, const Q5f1nNoStr *key);
}

struct Q5f1nNoHeapScope {
    u32 old;
    Q5f1nNoHeapScope() { old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5f1n_no_uptr)lbl_88D41FC0); }
    ~Q5f1nNoHeapScope() { ts4_thread_slot_word_exchange_88198CE0(old); }
};

extern "C" Q5f1nNoObj *ts4_named_object_get_881EB668(Q5f1nNoOwner *self, Q5f1nNoStr name)
{
    Q5f1nNoObj *r;
    Q5f1nNoStr k(name);
    Q5f1nNoNode *n;
    ts4_string_map_chars_8819BA08(&k);
    {
        u32 a, b, c;
        Q5f1nNoTable *t = (Q5f1nNoTable *)(self->base + 0x14d0);
        n = ts4_string_table_find_881FBA58(t, &k, &c, &b, &a);
    }
    if (n != 0) {
        if (ts4_if_call_seq_u32_off0_881ED4C8(&name, &k))
            ts4_if_call_seq_u32_off0_8819B0C8(&n->value->name, &name);
        r = n->value;
    } else {
        Q5f1nNoObj *(*create)(void) = self->kind->factory->create;
        if (create == 0)
            r = 0;
        else
            r = create();
        if (!r->vt->load(r, &name)) {
            {
                Q5f1nNoRawStr t1, t2;
                ts4_log_format_881E4EC0(ts4_loop_get_u32_off0_881977B0(&t2, ts4_loop_get_u32_off0_881C2190(&t1, lbl_880E90C8, &name), lbl_880E81C8)->p);
                ts4_call_seq_u32_off0_8819AD80(&t2);
                ts4_call_seq_u32_off0_8819AD80(&t1);
            }
            r->vt->destroy(r, 0);
            ts4_handler_run_node_881992A8(0, r);
            r = 0;
        }
        {
            Q5f1nNoHeapScope scope;
            if (r != 0)
                *ts4_htable_find_or_add_881EE128((Q5f1nNoTable *)(self->base + 0x14d0), &k) = r;
        }
    }
    return r;
}
