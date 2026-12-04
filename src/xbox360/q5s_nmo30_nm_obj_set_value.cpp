/* nmo30: 0x881D0960 - set a float value on an object and its children (vtable slot 0x5c):
 * write it into the reference slot (+0x24; free the slot back to pool lbl_88C6C2A0 when it has no
 * holder/ref and is not locked), and when flag 0x2 at +0x40 is set push a {0, +0x38, 0.0f} record
 * through 0x881D02C0 under the "lbl_880E7D94" name (same shape as 881CFC90). LTCG, /Oc, no context.
 * Codegen: C++ needed. The slot handle is a 4-byte struct {int} with operator->; reading it once
 * through an inline getter that returns the struct by value gives the target's `clrrwi r11,r11,0`
 * (lever BU). Re-reading self->slot for each use keeps the `if (s)` null test before the free.
 * The lock bit test needs a bool getter (extrwi, not rlwinm). The volatile store of the pool head
 * puts `s->next = head` before the head store. */
#ifndef _MSC_VER
typedef __UINTPTR_TYPE__ q5s_nmo30_fs_uptr;
#else
typedef unsigned int q5s_nmo30_fs_uptr;
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30FsSlot {
    struct Q5sNmo30FsSlot *next; /* +0x0 (pool link) */
    u32 w4;
    int holder;  /* +0x8 */
    int wc;        /* +0xc */
    void *owner;   /* +0x10 */
    float value;   /* +0x14 */
    u32 flags;     /* +0x18 */
} Q5sNmo30FsSlot;
typedef struct Q5sNmo30FsPool { Q5sNmo30FsSlot *head; } Q5sNmo30FsPool;
typedef struct Q5sNmo30FsKey { u32 w; } Q5sNmo30FsKey;
typedef struct Q5sNmo30FsRec {
    u32 a;      /* +0x0 */
    u32 b;      /* +0x4 */
    float c;    /* +0x8 */
} Q5sNmo30FsRec;
typedef struct Q5sNmo30FsBig {
    u8 pad0[0x380];
    char *elems;  /* +0x380 */
    u32 count;    /* +0x384 */
    u8 pad388[8];
    u8 sub[0x30]; /* +0x390 */
} Q5sNmo30FsBig;
typedef struct Q5sNmo30FsObj Q5sNmo30FsObj;
struct Q5sNmo30FsHnd { int h; Q5sNmo30FsSlot *operator->() const { return (Q5sNmo30FsSlot *)(q5s_nmo30_fs_uptr)(unsigned int)h; } };
typedef struct Q5sNmo30FsVt { void *s[23]; void (*set_value)(Q5sNmo30FsObj *o, float v); } Q5sNmo30FsVt;
struct Q5sNmo30FsObj {
    Q5sNmo30FsVt *vt;
    u8 pad04[0x10];
    Q5sNmo30FsObj *child;  /* +0x14 */
    Q5sNmo30FsObj *sibling;/* +0x18 */
    u8 pad1c[8];
    Q5sNmo30FsHnd slot;   /* +0x24 */
    u8 pad28[0x10];
    u32 x38;    /* +0x38 */
    u32 pad3c;
    u32 flags;  /* +0x40 */
};
extern "C" Q5sNmo30FsPool lbl_88C6C2A0;
extern "C" void fn_881C3428(Q5sNmo30FsSlot *slot, u32 a);
extern "C" void ts4_if_call_seq_u32_off10_881C3820(Q5sNmo30FsSlot *slot);
extern "C" void ts4_if_call_seq_u32_off30_881CF660(Q5sNmo30FsKey *out, Q5sNmo30FsObj *self, char **name);
extern "C" void ts4_call_seq_u32_off0_8819AD80(void *p);
extern "C" void *fn_8818EB10(char **out, Q5sNmo30FsKey *k);
extern "C" void ts4_call_seq_u32_off380_881C6390(Q5sNmo30FsBig *b);
extern "C" void ts4_call_seq_fn_881B19A0_881C6008(void *p);
extern "C" void ts4_each_call_881C2390(char *elems, u32 count);
extern "C" void *ts4_assign_text_from_c_string(char **out, const char *s);
extern "C" void fn_881D02C0(Q5sNmo30FsObj *self, void *name, Q5sNmo30FsRec *r, Q5sNmo30FsBig *b);
extern "C" const char lbl_880E7D94[];
extern "C" const float g_ts4_event_value;

static inline u8 q5s_nmo30_fs_empty(Q5sNmo30FsSlot *s)
{
    return (s->holder == 0 && s->wc == 0) ? 1 : 0;
}

#define Q5S_SLOT(o) ((o)->slot.operator->())
static inline Q5sNmo30FsHnd q5s_nmo30_fs_get(Q5sNmo30FsObj *o) { return o->slot; }
static inline bool q5s_nmo30_fs_locked(Q5sNmo30FsSlot *s) { return ((s->flags >> 28) & 1) != 0; }
extern "C" void ts4_obj_set_value_881D0960(Q5sNmo30FsObj *self, float v)
{
    Q5sNmo30FsObj *c;
    if (self->slot.h != 0) {
        q5s_nmo30_fs_get(self)->value = v;
        fn_881C3428(Q5S_SLOT(self), 0);
        if (q5s_nmo30_fs_empty(Q5S_SLOT(self)) && !q5s_nmo30_fs_locked(Q5S_SLOT(self))) {
            Q5sNmo30FsSlot *s = Q5S_SLOT(self);
            if (s != 0) {
                Q5sNmo30FsSlot *h;
                ts4_if_call_seq_u32_off10_881C3820(s);
                h = lbl_88C6C2A0.head;
                s->next = h;
                *(Q5sNmo30FsSlot *volatile *)&lbl_88C6C2A0.head = s;
            }
            self->slot.h = 0;
        }
    }
    if (self->flags & 2) {
        char *name;
        Q5sNmo30FsKey k;
        Q5sNmo30FsRec r;
        Q5sNmo30FsBig big;
        ts4_assign_text_from_c_string(&name, lbl_880E7D94);
        ts4_if_call_seq_u32_off30_881CF660(&k, self, &name);
        ts4_call_seq_u32_off0_8819AD80(&name);
        r.a = 0;
        r.b = self->x38;
        r.c = g_ts4_event_value;
        ts4_call_seq_u32_off380_881C6390(&big);
        fn_881D02C0(self, fn_8818EB10(&name, &k), &r, &big);
        ts4_call_seq_fn_881B19A0_881C6008(big.sub);
        if (big.elems)
            ts4_each_call_881C2390(big.elems, big.count);
        ts4_call_seq_u32_off0_8819AD80(&k);
    }
    for (c = self->child; c != 0; c = c->sibling)
        c->vt->set_value(c, v);
}
