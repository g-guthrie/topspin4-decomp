/* 0x881E0CA0: forward counterpart of ts4_chain_pull_slot_values_881E0E28
 * (q5s_nmo26_nm_chain_slot_values.c): runs ts4_call_seq_lbl_880E8AE8_881E0A88,
 * then for i = 0 .. count-2 copies the value (+0x6d8) of the holder in the
 * reference slot of items[i+1]->owner (slot created lazily, inline
 * addref/release) into items[i]->value, or 0.0f without a holder; the last
 * item gets 0.0f. Then cur = (cur + 1) % ts4_if_call_seq_u8_off7d_881E1480(self),
 * fn_881DF5E0(self), and clears flag 0x40 at +0x7c.
 * Route: ltcg, no /Oc (lever DP: the target keeps the divwu trap twllei). */
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sf_u32;
typedef unsigned char q5s_nmo27_sf_u8;
#ifdef _MSC_VER
typedef __int64 q5s_nmo27_sf_i64;
typedef unsigned __int64 q5s_nmo27_sf_u64;
typedef unsigned int q5s_nmo27_sf_uptr;
#else
typedef long long q5s_nmo27_sf_i64;
typedef unsigned long long q5s_nmo27_sf_u64;
typedef __UINTPTR_TYPE__ q5s_nmo27_sf_uptr;
#define __forceinline inline
#endif
typedef struct Q5sNmo27SfHolder Q5sNmo27SfHolder;
typedef struct Q5sNmo27SfHolderVt { void *s[2]; void (*destroy)(Q5sNmo27SfHolder *h); } Q5sNmo27SfHolderVt;
struct Q5sNmo27SfHolder { Q5sNmo27SfHolderVt *vt; long refs; q5s_nmo27_sf_u8 pad8[0x6d0]; float value; /* +0x6d8 */ };
typedef struct Q5sNmo27SfSlot { q5s_nmo27_sf_u32 w0, w4; Q5sNmo27SfHolder *holder; q5s_nmo27_sf_u32 wc; void *owner; } Q5sNmo27SfSlot;
typedef struct Q5sNmo27SfOwner { q5s_nmo27_sf_u8 pad00[0x24]; int slot; } Q5sNmo27SfOwner;
typedef struct Q5sNmo27SfItem { q5s_nmo27_sf_u8 pad00[0x18]; Q5sNmo27SfOwner *owner; q5s_nmo27_sf_u8 pad1c[4]; float value; } Q5sNmo27SfItem;
typedef struct Q5sNmo27SfSelf Q5sNmo27SfSelf;
typedef struct Q5sNmo27SfSelfVt { void *s[20]; void (*set)(Q5sNmo27SfSelf *s, q5s_nmo27_sf_u32 v); } Q5sNmo27SfSelfVt;
struct Q5sNmo27SfSelf {
    Q5sNmo27SfSelfVt *vt;
    q5s_nmo27_sf_u8 pad04[0x24];
    q5s_nmo27_sf_u32 cur; /* +0x28 */
    q5s_nmo27_sf_u8 pad2c[0x1c];
    Q5sNmo27SfItem **items; /* +0x48 */
    q5s_nmo27_sf_u32 count;              /* +0x4c */
    q5s_nmo27_sf_u8 pad50[0x2c];
    q5s_nmo27_sf_u8 flags;               /* +0x7c */
};
void *ts4_node_pool_alloc_8818F1D8(void *pool);
extern char lbl_88C6C2A0[];
q5s_nmo27_sf_u64 ts4_refslot_ctor_881C2C38(void *mem);
extern const float g_ts4_event_value;
extern void fn_881DF5E0(Q5sNmo27SfSelf *self);

static __forceinline Q5sNmo27SfSlot *q5s_nmo27_sf_slot(Q5sNmo27SfOwner *o)
{
    if (o->slot == 0) {
        void *mem = ts4_node_pool_alloc_8818F1D8(lbl_88C6C2A0);
        q5s_nmo27_sf_u64 v = mem ? ts4_refslot_ctor_881C2C38(mem) : 0;
        o->slot = (int)(q5s_nmo27_sf_i64)v;
        ((Q5sNmo27SfSlot *)(q5s_nmo27_sf_uptr)(unsigned int)v)->owner = o;
    }
    return (Q5sNmo27SfSlot *)(q5s_nmo27_sf_uptr)o->slot;
}

extern void ts4_call_seq_lbl_880E8AE8_881E0A88(Q5sNmo27SfSelf *self);
extern q5s_nmo27_sf_u32 ts4_if_call_seq_u8_off7d_881E1480(Q5sNmo27SfSelf *self);

void ts4_chain_push_slot_values_881E0CA0(Q5sNmo27SfSelf *self)
{
    q5s_nmo27_sf_u32 i;
    float def;
    ts4_call_seq_lbl_880E8AE8_881E0A88(self);
    def = g_ts4_event_value;
    for (i = 0; i < self->count - 1; i++) {
        Q5sNmo27SfHolder *h = q5s_nmo27_sf_slot(self->items[i + 1]->owner)->holder;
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
    self->items[self->count - 1]->value = def;
    self->cur = (self->cur + 1) % ts4_if_call_seq_u8_off7d_881E1480(self);
    fn_881DF5E0(self);
    self->flags &= ~0x40;
}
