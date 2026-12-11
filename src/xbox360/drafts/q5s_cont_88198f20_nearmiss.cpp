/* nearmiss: 41 off (one instruction short, everything after shifts); concrete blocker: the memmove source &items[idx + 1] is emitted as idx*4 + ((base + 8) + 4) from a second, un-CSEd base+8 in the target, while every C/C++ form tried (&a[i+1], (a+1)+i, &(&a[i])[1], next=a+1, j=i+1, first/last pointer copy) folds it to base+0xc. Probably an STL fixed-array erase helper whose exact shape is unknown. Check: fn_check_ltcg --flags /Oc --include ts4_global_holder_88198C50 --context flags(/Ob1):src/xbox360/cx29_c.c --context flags(/Ob1):src/xbox360/fk6_000.c --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Ts4Handler {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void release();
    virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70();
    virtual void attach(void *owner);
    unsigned char pad[0x68];
    int slot;
};
struct Ts4LockHolder { void *vt; unsigned int f4; unsigned char cs[0x1c]; };
struct Ts4HandlerTable { int last; int f4; Ts4Handler *items[20]; };

extern "C" Ts4LockHolder *ts4_global_holder_88198C50(void);
extern "C" void RtlEnterCriticalSection(void *cs);
extern "C" void RtlLeaveCriticalSection(void *cs);
extern "C" void *fn_88562DC0(void *dst, const void *src, unsigned int n);
extern "C" Ts4HandlerTable lbl_88D3E3B8;

static __forceinline int ts4_handler_index(Ts4Handler *h)
{
    int i;
    RtlEnterCriticalSection(ts4_global_holder_88198C50()->cs);
    for (i = 0; i <= lbl_88D3E3B8.last; i++) {
        if (lbl_88D3E3B8.items[i] == h) {
            RtlLeaveCriticalSection(ts4_global_holder_88198C50()->cs);
            return i;
        }
    }
    RtlLeaveCriticalSection(ts4_global_holder_88198C50()->cs);
    return -1;
}

static __forceinline void ts4_ptr_array_remove(Ts4Handler **a, int i)
{
    Ts4Handler **next = a + 1;
    fn_88562DC0(&a[i], &next[i], (0x13 - i) * 4);
}

extern "C" void ts4_handler_unregister_88198F20(Ts4Handler *h)
{
    int idx;
    int i;
    int last;
    if (h == 0)
        return;
    RtlEnterCriticalSection(ts4_global_holder_88198C50()->cs);
    idx = ts4_handler_index(h);
    if (idx != -1) {
        ts4_ptr_array_remove(lbl_88D3E3B8.items, idx);
        last = --lbl_88D3E3B8.last;
        for (i = idx; i < last; i++)
            lbl_88D3E3B8.items[i]->slot = lbl_88D3E3B8.items[i]->slot - 1;
        h->attach(0);
        h->release();
        h->slot = -1;
    }
    RtlLeaveCriticalSection(ts4_global_holder_88198C50()->cs);
}
