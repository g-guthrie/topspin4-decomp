/* World subsystem, round 8 (solver w4): xdata handle list lookup by value (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
typedef struct W4Mgr {
    char p0[0x20];
    TS4_VECTOR(Ts4RendHandle) handles;   /* +0x20 */
    TS4_VECTOR(Ts4RendHandle) pending;   /* +0x2C */
    int f38;
    int f3c;                             /* +0x3C */
} W4Mgr;
static u8 w4_invalid(Ts4RendHandle *r) { return (u32)r->node == 0 || r->offset == 0xfffff; }
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendHandle *h);
typedef TS4_VECTOR(Ts4RendHandle) W4HVec;
static int w4_vsize(W4HVec *v) { return v->end - v->begin; }
/* 0x888C92A0: returns (through out) the handle-list entry (+0x20) whose pending-list (+0x2C) entry has a valid
   field 0x634DE3B3 equal to value, or the invalid handle {0, 0xFFFFF, 0}; only searched when the pending list is
   non-empty and not longer than the handle list. The parameter copies (want/res/mgr) are needed for the target's
   (offset, base) add order before the forward call; the entry is read through self (not v) for the clrrwi copy. */
Ts4RendHandle *ts4_world_find_handle_888C92A0(Ts4RendHandle *out, W4Mgr *self, int value)
{
    int want = value;
    Ts4RendHandle *res = out;
    W4Mgr *mgr = self;
    W4HVec *v = (W4HVec *)&mgr->handles;
    int n = mgr->pending.end - mgr->pending.begin;
    int hs = v->end - v->begin;
    int idx = -1;
    res->node = 0;
    res->offset = 0xfffff;
    res->extra = 0;
    if (n > 0 && n <= hs) {
        int i;
        for (i = 0; i < n; i++) {
            Ts4RendHandle r;
            u32 k = 0x634de3b3;
            ts4_handle_forward_88150770(&r, &mgr->pending.begin[i], &k);
            if (!w4_invalid(&r) && ts4_gp0_xdata_get_int32_88163D18(&r) == want) {
                idx = i;
                break;
            }
        }
    }
    if (idx >= 0 && w4_vsize(v) > idx) {
        Ts4RendHandle h = mgr->handles.begin[idx];
        *res = h;
    }

    return res;
}
