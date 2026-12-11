/* nearmiss: 28 off (perm not run); LTCG /Oc, contexts q5s_eng_r15_wstring_assign.c q5s_eng_svc_name_get.cpp cx11_core_c.c d7w_node_visit_8860DBC8.cpp pp1_pool_primer.c; slot field store scheduling and queue push register choice */
typedef unsigned int u32;
typedef unsigned char u8;
struct Ts4HeapRoot { char pad_00[0x24]; void *fallback; };
extern "C" Ts4HeapRoot *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Ts4HeapRoot *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);
extern "C" void fn_885651F8(void *p);
static inline void heap_free(void *p)
{
    Ts4HeapRoot *h = lbl_88D45B38;
    if (h) {
        void *r = ts4_find_range_owner_8860D360(h, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(h->fallback, p);
    } else {
        fn_885651F8(p);
    }
}
struct Q5f1lWStr {
    void *data; u32 len; u32 cap;
    Q5f1lWStr(const Q5f1lWStr &o);
    ~Q5f1lWStr() { if (data) heap_free(data); }
};
extern "C" Q5f1lWStr *ts4_wstring_assign_881AAE70(Q5f1lWStr *self, const Q5f1lWStr *s);
extern "C" const char *ts4_svc_name_get_88611620(void *svc, u32 name);
struct Q5f1lLock {
    virtual void v0();
    virtual void Lock();
    virtual void Unlock();
};
struct Q5f1lSlot {
    char pad0[0x10];
    u32 f10;
    void *text;
    u32 kind;
    u8 f1c;
    u32 f20;
    u8 f24;
    u32 f28;
    u32 pad2c;
    const char *label_a;
    const char *label_b;
    u32 f38;
    u8 used;
    char pad3d[0x13];
    u32 f50;
    char pad54[8];
    Q5f1lWStr name;
    u32 f68;
};
struct Q5f1lQItem { u8 done; Q5f1lSlot *slot; };
struct Q5f1lQueue {
    char pad0[0x1C];
    u32 cap;
    Q5f1lQItem *items;
    u32 pad24;
    u32 tail;
    u32 count;
    void push(Q5f1lSlot *s)
    {
        items[tail].done = 0;
        items[tail].slot = s;
        tail = (tail + 1) % cap;
        count++;
    }
};
struct Q5f1lMgr {
    char pad0[0x1C];
    Q5f1lQueue *queue;
    void *svc;
    Q5f1lSlot slots[16];
    Q5f1lLock lock;
};
extern "C" Q5f1lSlot *ts4_prompt_slot_open_88625EA8(Q5f1lMgr *self, Q5f1lWStr name, u32 a5, u32 a6, u32 kind, u32 a8,
                                                 u32 a9, u8 a10, u8 a11)
{
    Q5f1lSlot *res = 0;
    Q5f1lSlot *s = 0;
    self->lock.Lock();
    for (u32 i = 0; i < 16; i++) {
        if (!self->slots[i].used) { s = &self->slots[i]; break; }
    }
    self->lock.Unlock();
    if (s) {
        ts4_wstring_assign_881AAE70(&s->name, &name);
        s->f38 = a9;
        s->used = 1;
        s->f68 = a5;
        switch (kind) {
        case 0:
            s->label_a = ts4_svc_name_get_88611620(self->svc, 0xBA6D9284);
            s->label_b = ts4_svc_name_get_88611620(self->svc, 0x611854FA);
            break;
        case 1:
            s->label_a = ts4_svc_name_get_88611620(self->svc, 0xBA6D9284);
            s->label_b = ts4_svc_name_get_88611620(self->svc, 0xB69B4294);
            break;
        case 2:
            s->label_a = ts4_svc_name_get_88611620(self->svc, 0x774917EC);
            s->label_b = ts4_svc_name_get_88611620(self->svc, 0xA41B67DC);
            break;
        }
        res = s;
        s->f28 = a6;
        s->f1c = a10;
        s->f10 = s->f50;
        s->text = s->name.data;
        s->f24 = a11;
        s->kind = kind;
        s->f20 = a8;
        self->queue->push(s);
    }
    return res;
}
