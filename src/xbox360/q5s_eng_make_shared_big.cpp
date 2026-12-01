/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): make_shared-style factory with a 0xC0-byte control block
 * (eng subsystem, Q5S round 3; small sibling in q5s_eng_make_shared_item.cpp).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_make_shared_big.json.
 *
 * 0x881BA630: allocate 0xDC bytes from the session heap (owner +0x2C, ts4_node_dispatch_8860DCF8 align 4,
 * kind 2). The control block gets the refcount header (vtable, weak 0, type hash 0xA0BDE62E, refs 1, +0x10 0),
 * three zero words at +0xB4, 0x20 zero bytes at +0x14 and then its own vtable. The payload at +0xC0 holds the
 * key, the {0xC0, control} handle, the 64-bit value and two zero fields.
 * The control block's vtable is stored twice with separate lis/addi pairs: the derived class has its own
 * vtable that the linker folded with the base one (/OPT:ICF). One symbol lets cl keep the address in r27
 * across the memset call, so the second store names the alias lbl_880D1F18_icf_b (same address).
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define TS4_SIZE_T unsigned int
#else
typedef unsigned long long u64;
#define TS4_SIZE_T __SIZE_TYPE__
#define __forceinline inline
#endif

extern "C" void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
extern "C" void *ts4_memset(void *d, int v, u32 n);
extern "C" char lbl_880D1F18[];          /* refcount base vtable */
extern "C" char lbl_880D1F18_icf_b[];    /* derived control-block vtable, folded onto 0x880D1F18 */

inline void *operator new(TS4_SIZE_T, void *p) { return p; }

struct Ts4MsbHeapOwner { char pad_000[0x2c]; void *heap; };

/* refcount header, written with volatile stores in source order */
struct Ts4MsbCtlHdr {
    void *vtbl;
    volatile u32 weak;
    volatile u32 type_hash;
    volatile u32 refs;
    volatile u32 f10;
};

struct Ts4MsbCtl {
    Ts4MsbCtlHdr h;                      /* +0x00 */
    u8 body[0xa0];                       /* +0x14 */
    volatile u32 t0, t1, t2;             /* +0xB4 */
    __forceinline Ts4MsbCtl()
    {
        h.weak = 0;
        h.type_hash = 0xA0BDE62E;
        *(void *volatile *)&h.vtbl = lbl_880D1F18;
        h.refs = 1;
        h.f10 = 0;
        t0 = 0;
        t1 = 0;
        t2 = 0;
        ts4_memset(body, 0, 0x20);
        *(void *volatile *)&h.vtbl = lbl_880D1F18_icf_b;
    }
};

#pragma pack(push, 4)
/* 8-byte handle {payload offset, control}; copied as one doubleword */
union Ts4MsbHandle {
    struct { u32 off; Ts4MsbCtl *ctl; } s;
    u64 q;
};
struct Ts4MsbItem {
    u32 key;                             /* +0x00 */
    Ts4MsbHandle self;                   /* +0x04 */
    u64 value;                           /* +0x0C */
    u32 f14;
    u8 f18;
    Ts4MsbItem(u32 k, const Ts4MsbHandle &h, u64 v) : key(k), value(v), f14(0), f18(0) { self.q = h.q; }
};
#pragma pack(pop)

/* Swing_DLL.xex 0x881BA630 */
extern "C" Ts4MsbItem *ts4_make_shared_big_881BA630(Ts4MsbHeapOwner *s, u32 key, u64 value)
{
    Ts4MsbHandle h;
    void *p = ts4_node_dispatch_8860DCF8(s->heap, 0xdc, 4, 2);
    Ts4MsbCtl *c = p ? new (p) Ts4MsbCtl : 0;
    h.s.ctl = c;
    h.s.off = 0xc0;
    return new ((char *)p + 0xc0) Ts4MsbItem(key, h, value);
}
