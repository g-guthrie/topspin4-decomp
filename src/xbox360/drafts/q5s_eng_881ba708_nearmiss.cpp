/* nearmiss: 2 off (LTCG /Oc, --context src/xbox360/pp1_pool_primer.c): the derived vtable's lis r4 is scheduled one slot later (after the type-hash stw) than in the target. Volatile ctor emulation of the refcount header; real C++ virtual classes drop the base vtable store. Blocker: no source form found for the scheduler tie; try real vtables once two ICF vtable symbols can share one address. */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): make_shared-style factory with a 0x13C-byte control block
 * (eng subsystem; sibling of q5s_eng_make_shared_big.cpp, same refcount header and ICF-folded vtable).
 * 0x881BA708: allocate 0x158 bytes from the heap at owner +0x2C. The control block gets the refcount header,
 * two zero words at +0x14, the word at +0x27C of the global lbl_88D45B1C object at +0x1C, two zero words at
 * +0x120 and then its own vtable (alias lbl_880D1F18_icf_b, folded onto 0x880D1F18). The payload at +0x13C
 * holds the key, the {0x13C, control} handle, the 64-bit value and two zero fields.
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
extern "C" char lbl_880D1F18[];          /* refcount base vtable */
extern "C" char lbl_880D1F18_icf_b[];    /* derived control-block vtable, folded onto 0x880D1F18 */

inline void *operator new(TS4_SIZE_T, void *p) { return p; }

struct Ts4MswHeapOwner { char pad_000[0x2c]; void *heap; };

/* refcount header (base part), written with volatile stores in source order */
struct Ts4MswCtlHdr {
    void *vtbl;
    volatile u32 weak;
    volatile u32 type_hash;
    volatile u32 refs;
    volatile u32 f10;
    __forceinline Ts4MswCtlHdr()
    {
        weak = 0;
        type_hash = 0xA0BDE62E;
        *(void *volatile *)&vtbl = lbl_880D1F18;
        refs = 1;
        f10 = 0;
    }
};

extern "C" char *lbl_88D45B1C;            /* engine globals; +0x27C is the default heap */

/* default allocator: copies the engine's default heap (inlined body of 0x8825AE98) */
struct Ts4MswAlloc {
    u32 heap;
    __forceinline Ts4MswAlloc() { heap = *(const u32 *)(lbl_88D45B1C + 0x27c); }
};

/* container at +0x14: two zero words and an allocator */
struct Ts4MswList {
    u32 first, last;
    Ts4MswAlloc alloc;
    __forceinline Ts4MswList() : first(0), last(0) {}
};

struct Ts4MswPair {
    volatile u32 a, b;
    __forceinline Ts4MswPair() { a = 0; b = 0; }
};

struct Ts4MswCtl : Ts4MswCtlHdr {
    Ts4MswList list;                     /* +0x014 */
    u8 body[0x100];                      /* +0x020 */
    Ts4MswPair tail;                     /* +0x120 */
    u8 pad128[0x14];
    __forceinline Ts4MswCtl() { *(void *volatile *)&vtbl = lbl_880D1F18_icf_b; }
};

#pragma pack(push, 4)
/* 8-byte handle {payload offset, control}; copied as one doubleword */
union Ts4MswHandle {
    struct { u32 off; Ts4MswCtl *ctl; } s;
    u64 q;
};
struct Ts4MswItem {
    u32 key;                             /* +0x00 */
    Ts4MswHandle self;                   /* +0x04 */
    u64 value;                           /* +0x0C */
    u32 f14;
    u8 f18;
    Ts4MswItem(u32 k, const Ts4MswHandle &h, u64 v) : key(k), value(v), f14(0), f18(0) { self.q = h.q; }
};
#pragma pack(pop)

/* Swing_DLL.xex 0x881BA708 */
extern "C" Ts4MswItem *ts4_make_shared_wide_881BA708(Ts4MswHeapOwner *s, u32 key, u64 value)
{
    Ts4MswHandle h;
    void *p = ts4_node_dispatch_8860DCF8(s->heap, 0x158, 4, 2);
    Ts4MswCtl *c = p ? new (p) Ts4MswCtl : 0;
    h.s.ctl = c;
    h.s.off = 0x13c;
    return new ((char *)p + 0x13c) Ts4MswItem(key, h, value);
}
