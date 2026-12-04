/* ts4_chain_pull_slot_values_881E0E28: calls self->vt[0x50/4](self, 1), sets flag 0x20 at +0x7c,
 * then for i = count-1 .. 1 copies the value (+0x6d8) of the holder in the
 * reference slot of items[i-1]->owner (slot created lazily as in
 * q5s_nmo19_nm_refslot_get_or_create.c, held with an inline addref/release)
 * into items[i]->value, or 0.0f when there is no holder; items[0] gets 0.0f.
 * Ends with fn_881DF5E0(self). Matched on the first try with the nmo19 slot
 * helper as __forceinline.
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_chain_pull_slot_values_881E0E28=0x881E0E28 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef __int64 q5s_nmo26_sv_i64;
typedef unsigned __int64 q5s_nmo26_sv_u64;
typedef unsigned int q5s_nmo26_sv_uptr;
#else
typedef long long q5s_nmo26_sv_i64;
typedef unsigned long long q5s_nmo26_sv_u64;
typedef __UINTPTR_TYPE__ q5s_nmo26_sv_uptr;
#define __forceinline inline
#endif
typedef struct Q5sNmo26SvHolder Q5sNmo26SvHolder;
typedef struct Q5sNmo26SvHolderVt { void *s[2]; void (*destroy)(Q5sNmo26SvHolder *h); } Q5sNmo26SvHolderVt;
struct Q5sNmo26SvHolder { Q5sNmo26SvHolderVt *vt; long refs; u8 pad8[0x6d0]; float value; /* +0x6d8 */ };
typedef struct Q5sNmo26SvSlot { u32 w0, w4; Q5sNmo26SvHolder *holder; u32 wc; void *owner; } Q5sNmo26SvSlot;
typedef struct Q5sNmo26SvOwner { u8 pad00[0x24]; int slot; } Q5sNmo26SvOwner;
typedef struct Q5sNmo26SvItem { u8 pad00[0x18]; Q5sNmo26SvOwner *owner; u8 pad1c[4]; float value; } Q5sNmo26SvItem;
typedef struct Q5sNmo26SvSelf Q5sNmo26SvSelf;
typedef struct Q5sNmo26SvSelfVt { void *s[20]; void (*set)(Q5sNmo26SvSelf *s, u32 v); } Q5sNmo26SvSelfVt;
struct Q5sNmo26SvSelf {
    Q5sNmo26SvSelfVt *vt;
    u8 pad04[0x44];
    Q5sNmo26SvItem **items; /* +0x48 */
    u32 count;              /* +0x4c */
    u8 pad50[0x2c];
    u8 flags;               /* +0x7c */
};
void *ts4_node_pool_alloc_8818F1D8(void *pool);
extern char lbl_88C6C2A0[];
q5s_nmo26_sv_u64 ts4_refslot_ctor_881C2C38(void *mem);
extern const float g_ts4_event_value;
extern void fn_881DF5E0(Q5sNmo26SvSelf *self);

static __forceinline Q5sNmo26SvSlot *q5s_nmo26_sv_slot(Q5sNmo26SvOwner *o)
{
    if (o->slot == 0) {
        void *mem = ts4_node_pool_alloc_8818F1D8(lbl_88C6C2A0);
        q5s_nmo26_sv_u64 v = mem ? ts4_refslot_ctor_881C2C38(mem) : 0;
        o->slot = (int)(q5s_nmo26_sv_i64)v;
        ((Q5sNmo26SvSlot *)(q5s_nmo26_sv_uptr)(unsigned int)v)->owner = o;
    }
    return (Q5sNmo26SvSlot *)(q5s_nmo26_sv_uptr)o->slot;
}

void ts4_chain_pull_slot_values_881E0E28(Q5sNmo26SvSelf *self)
{
    u32 i;
    float def;
    self->vt->set(self, 1);
    self->flags |= 0x20;
    def = g_ts4_event_value;
    for (i = self->count - 1; i != 0; i--) {
        Q5sNmo26SvHolder *h = q5s_nmo26_sv_slot(self->items[i - 1]->owner)->holder;
        float v;
        if (h != 0)
            _InterlockedIncrement(&h->refs);
        v = h ? h->value : def;
        self->items[i]->value = v;
        if (h != 0) {
            if (_InterlockedDecrement(&h->refs) == 0)
                h->vt->destroy(h);
        }
    }
    self->items[0]->value = def;
    fn_881DF5E0(self);
}
