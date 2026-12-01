/* q5s_cont r8: codec/handler registry lookup under the global lock (LTCG route, /Oc). */
#include "include/ts4/ts4.h"

struct Ts4Handler {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual unsigned char accepts(void *item);
    virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual unsigned int priority();
};
struct Ts4LockHolder { void *vt; unsigned int f4; unsigned char cs[0x1c]; };

extern "C" Ts4LockHolder *ts4_global_holder_88198C50(void);
extern "C" void RtlEnterCriticalSection(void *cs);
extern "C" void RtlLeaveCriticalSection(void *cs);
extern "C" Ts4Handler *ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8(void);
extern "C" Ts4Handler *lbl_88D3E3C0[];

/* 0x88198E08: pick the registered handler that accepts item with the lowest priority;
 * fall back to the default handler, returning 0 when that one refuses the item too. */
extern "C" Ts4Handler *ts4_handler_find_best_88198E08(void *item)
{
    Ts4Handler *best;
    unsigned int best_prio;
    int i;
    RtlEnterCriticalSection(ts4_global_holder_88198C50()->cs);
    best = 0;
    best_prio = 0xFFFFFFFFu;
    for (i = 0; i <= ((int *)lbl_88D3E3C0)[-2]; i++) {
        if (lbl_88D3E3C0[i] && lbl_88D3E3C0[i]->accepts(item) && lbl_88D3E3C0[i]->priority() < best_prio) {
            best_prio = lbl_88D3E3C0[i]->priority();
            best = lbl_88D3E3C0[i];
        }
    }
    if (!best) {
        best = ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8();
        if (!best->accepts(item)) {
            RtlLeaveCriticalSection(ts4_global_holder_88198C50()->cs);
            return 0;
        }
    }
    RtlLeaveCriticalSection(ts4_global_holder_88198C50()->cs);
    return best;
}
