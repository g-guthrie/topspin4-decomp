/* nearmiss: size 0x43c vs 0x430, frame 0x260 vs 0x250; blocker: forceinline LayerRef dtor emits lwz r11;mr r3,r11 (3x) and slot layout differs; the non-forceinline release member keeps the null check. Needs a source form for the 0x881E9010 smart-pointer release that loads r3 directly without a null test. */
/* Layer list visibility refresh (eng subsystem). */
#include "include/ts4/ts4.h"
#ifndef _MSC_VER
#define __forceinline inline
#define __restrict
#endif

extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct LuaObj {
    LuaObj *next;
    LuaObj *prev;
    int tt;
    int pad;
    union { double n; void *p; };
    void **state;
    int pad1c;
    ~LuaObj();
};

struct LuaIter {
    LuaObj table;
    LuaObj key;
    LuaObj value;
    unsigned char done;
};

extern "C" void ts4_lua_ref_reset_881B19A0(LuaObj *r);
extern "C" LuaObj *fn_88837880(LuaObj *out, LuaObj *table, const char *name);
extern "C" LuaIter *ts4_call_seq_u32_off18_88835540(LuaIter *it, LuaObj *table);
extern "C" unsigned char fn_888350C8(void **L, LuaObj *value, LuaObj *table, LuaObj *key);

inline LuaObj::~LuaObj() { ts4_lua_ref_reset_881B19A0(this); }

struct StrMgr { virtual void s0(); virtual void s1(); virtual void free_hdr(Ts4StrHdr *h); };

struct Text {
    Ts4String s;
    ~Text()
    {
        Ts4StrHdr *h = TS4_STR_HDR(&s);
        if (_InterlockedDecrement((volatile long *)&h->refs) == 0)
            ((StrMgr *)h->alloc)->free_hdr(h);
    }
};

struct Layer {
    virtual void s0();
    virtual void s1();
    virtual void destroy();
    volatile long refs;
    char pad[0xb2 - 8];
    bool visible;
};

struct LayerRef {
    Layer *p;
    __forceinline ~LayerRef()
    {
        Layer *q = p;
        if (_InterlockedDecrement(&q->refs) == 0)
            q->destroy();
        p = 0;
    }
};

extern "C" void *ts4_assign_text_from_c_string(Text *out, const char *s);
extern "C" LayerRef ts4_if_get_u32_off4_881E9010(void *mgr, Text *name);
extern "C" void *lbl_88D41FC4;
extern "C" char lbl_880E9B2C[];

struct Item {
    char pad[0x70];
    LuaObj table;
    char pad90[0xb2 - 0x90];
    unsigned char visible;
};

struct Node {
    Node *next;
    Node *prev;
    char pad8[6];
    unsigned char active;
    char padf;
    Item *item;
};

struct List {
    char pad[0x14];
    Node *head;
    Node *tail;
};

struct Owner {
    char pad[0x10];
    List *list;
    char pad14[0x3c - 0x14];
    void *solo;
};

#define SET_LINKED(ITEM, V) \
{ \
    LuaObj names; \
    fn_88837880(&names, &(ITEM)->table, lbl_880E9B2C); \
    { \
        LuaIter it; \
        ts4_call_seq_u32_off18_88835540(&it, &names); \
        while (!it.done) { \
            { \
                Text name; \
                ts4_assign_text_from_c_string(&name, (const char *)it.key.p + 0x18); \
                LayerRef l = ts4_if_get_u32_off4_881E9010(lbl_88D41FC4, &name); \
                Layer *__restrict p = l.p; \
                p->visible = V; \
            } \
            if (!fn_888350C8(it.value.state, &it.value, &it.table, &it.key)) \
                it.done = 1; \
        } \
    } \
}

extern "C" void ts4_layer_list_refresh_88203EF0(Owner *self)
{
    if (self->solo) {
        for (Node *n = self->list->tail, *h = self->list->head; n; n = n->prev) {
            if (h != n) {
                n->item->visible = 0;
                SET_LINKED(n->item, false)
            }
        }
    } else {
        unsigned char first = 1;
        for (Node *n = self->list->head; n; n = n->next) {
            if (n->active) {
                n->item->visible = first;
                first = 0;
                SET_LINKED(n->item, true)
            } else {
                SET_LINKED(n->item, true)
            }
        }
    }
}
