/* nearmiss: size 0x30c vs 0x314 (2 insns short, rest is register numbering); blocker: the saved slot word
 * (target r24, allocated last) is coalesced with the restore value here, so the two `mr r31,r24` copies at the
 * inlined restores are missing and the non-volatile numbering shifts (ours old=r31, self=r30, name=r29).
 * State: LTCG /Oc, contexts flags(/Ob1):q5s_cont_r8_thread_slot_exchange.c, flags(/Ob1):q5s_input_misc.c,
 * fk_023.c, flags(/Ob1):assign_text_from_c_string.c, flags(/Ob1):q5s_eng_luaobj_reset.c, pp1_pool_primer.c.
 * Facts found:
 *  - Target inlines the slot-word exchange (0x88198CE0) at the return-0 exit and the inner-loop return-1 exit,
 *    but calls it at entry and at the node-name return-1 exit; the guard dtor (0x881E3988) is inlined at all
 *    three exits. A plain scope class gives all-inlined or all-called; the explicit form below (tri-state scan
 *    helper + inline restore twice + one call) reproduces the layout.
 *  - The text pointer must live in a register across the compare (target r31): the raw/owner split below does
 *    that; reading it from the stack object reloads it after fn_885630C0 (noalias on the prototype did not help).
 *  - Equality must be `if (len != len) return false; return cmp == 0;` (the ?: form flips the branch).
 *  - The plain scope-class form with every exchange called (flags(/Ob1): on the exchange context) has the
 *    target's register numbering from +0x0 (old = r24); only the two inlined restores are missing. So the
 *    original is a scope class whose destructor was inlined at two of three exits by the linker.
 *  - Same mix elsewhere (exchange called at entry, restore inlined at late exits, called at early exits):
 *    0x881EBA18, 0x8818F500, 0x8818FC30, 0x881E6328, 0x881E65A8, 0x88195578, 0x8818CB08, 0x881E7A80,
 *    0x881E8990, 0x88640A30 (none matched yet). #pragma inline_depth is ignored under LTCG.
 * Tried for the coalescing: helper textually identical to the exchange, a scope object with leave methods,
 * a cross-module inlined twin, two-variable restore helper: all coalesce. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "include/ts4/ts4.h"

typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5f1n_lniu_uptr;
#else
typedef unsigned long q5f1n_lniu_uptr;
#endif

extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct LniuHeap { u8 pad[0x6c]; u32 slot_off; };
struct LniuObj;
struct LniuIter;

extern "C" {
extern void *lbl_88D459B4;
extern LniuHeap *lbl_88D41FC0;
extern char lbl_880E9B2C[];
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
void ts4_lua_ref_reset_881B19A0(LniuObj *o);
LniuObj *fn_88837880(LniuObj *out, LniuObj *table, const char *name);
void ts4_call_seq_u32_off18_88835540(LniuIter *it, LniuObj *t);
u8 fn_888350C8(void *state, LniuObj *t, LniuObj *key, LniuObj *value);
int fn_885630C0(const char *a, const char *b, int n);
}

static inline void lniu_restore(u32 old)
{
    u32 v = old;
    u32 *p = (u32 *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
    if (old == 0) {
        v = *(u32 *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
        if (v == 0)
            v = (u32)-1;
    }
    *p = v;
}

struct LniuGuard {
    LniuHeap *heap;
    u8 saved;
    LniuGuard(LniuHeap *h)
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
    ~LniuGuard()
    {
        if (heap != 0) {
            u8 *base = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4) + 0x18;
            u8 *rec = heap->slot_off + base;
            rec[1] = saved;
        }
    }
};

struct LniuObj {
    LniuObj *next;
    LniuObj *prev;
    int tt;
    int pad;
    char *p;
    u32 hi;
    void *state; /* +0x18 */
    u32 pad1c;
    ~LniuObj() { ts4_lua_ref_reset_881B19A0(this); }
};

struct LniuIter {
    LniuObj key;
    LniuObj value;
    LniuObj table;
    u8 done;
    LniuIter(LniuObj *t) { ts4_call_seq_u32_off18_88835540(this, t); }
    bool IsValid() const { return !done; }
    void Next()
    {
        if (!fn_888350C8(table.state, &table, &key, &value))
            done = 1;
    }
};

struct LniuStrMgr { virtual void s0(); virtual void s1(); virtual void free_hdr(Ts4StrHdr *h); };

struct LniuRawText { char *data; };
struct LniuText {
    char *data;
    LniuText(const LniuRawText &r) : data(r.data) {}
    ~LniuText()
    {
        Ts4StrHdr *h = (Ts4StrHdr *)data - 1;
        if (_InterlockedDecrement((volatile long *)&h->refs) == 0)
            ((LniuStrMgr *)h->alloc)->free_hdr(h);
    }
    int length() const { return ((Ts4StrHdr *)data - 1)->length; }
    bool operator==(const LniuText &o) const
    {
        if (length() != o.length()) return false;
        return fn_885630C0(data, o.data, length()) == 0;
    }
};
extern "C" void *ts4_assign_text_from_c_string(LniuRawText *out, const char *s);

struct LniuItem { u8 pad[0x70]; LniuObj table; };
struct LniuNode {
    LniuNode *next;
    LniuNode *prev;
    LniuText name;
    u8 kind;
    u8 pad[3];
    LniuItem *item;
};
struct LniuList { u8 pad[0x14]; LniuNode *head; };
struct LniuOwner { u8 pad[0x10]; LniuList *list; };

static __forceinline int lniu_scan(LniuOwner *self, LniuText *name)
{
    LniuGuard g(lbl_88D41FC0);
    for (LniuNode *n = self->list->head; n; n = n->next) {
        if (n->kind == 1) {
            LniuObj names;
            fn_88837880(&names, &n->item->table, lbl_880E9B2C);
            for (LniuIter it(&names); it.IsValid(); it.Next()) {
                LniuRawText raw;
                ts4_assign_text_from_c_string(&raw, it.value.p + 0x18);
                LniuText t(raw);
                if (t == *name)
                    return 1;
            }
        } else {
            if (n->name == *name)
                return 2;
        }
    }
    return 0;
}

extern "C" bool ts4_layer_name_in_use_88201BA0(LniuOwner *self, LniuText *name)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0((u32)(q5f1n_lniu_uptr)lbl_88D41FC0);
    int r = lniu_scan(self, name);
    if (r == 2) {
        ts4_thread_slot_word_exchange_88198CE0(old);
        return true;
    }
    if (r == 1) {
        lniu_restore(old);
        return true;
    }
    lniu_restore(old);
    return false;
}
