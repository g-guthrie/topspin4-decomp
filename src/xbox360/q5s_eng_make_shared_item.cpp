/* Engine: allocate a refcounted control block plus a 0x1C-byte payload in one
 * 0x40-byte node (make_shared style). Control block: vtable lbl_880D1F18,
 * type hash 0xA0BDE62E, refcount 1. The payload starts at +0x24 and holds the
 * caller's key word plus a {offset, control} handle back to the block. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define __SIZE_TYPE__ unsigned int
#else
typedef unsigned long long u64;
#endif

extern "C" void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
extern "C" char lbl_880D1F18[];

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Ts4MsHeapOwner { char pad_000[0x2c]; void *heap; };
struct Ts4MsSession { char pad_000[0x1c]; Ts4MsHeapOwner *owner; };

/* control block header (0x1C bytes); written with volatile stores in source order */
struct Ts4MsCtl {
    void *vtbl;
    volatile u32 weak;
    volatile u32 type_hash;
    volatile u32 refs;
    volatile u32 f10;
    volatile u32 f14;
    volatile u32 f18;
    Ts4MsCtl()
    {
        weak = 0;
        type_hash = 0xA0BDE62E;
        *(void *volatile *)&vtbl = lbl_880D1F18;
        refs = 1;
        f10 = 0;
        f14 = 0;
        f18 = 0;
    }
};

#pragma pack(push, 4)
/* 16-byte handle: payload offset in block, control pointer, two zero words */
union Ts4MsHandle {
    struct { u32 off; Ts4MsCtl *ctl; u32 a; u32 b; } s;
    u64 q[2];
};
struct Ts4MsItem {
    u32 key;
    Ts4MsHandle self;
    u32 f14;
    u8 f18;
    Ts4MsItem(u32 k, const Ts4MsHandle &h) : key(k), f14(0), f18(0)
    {
        self.q[0] = h.q[0];
        self.q[1] = h.q[1];
    }
};
#pragma pack(pop)

/* 0x881AB830 */
extern "C" Ts4MsItem *ts4_make_shared_item_881AB830(Ts4MsSession *s, u32 key)
{
    Ts4MsHandle h;
    h.s.a = 0;
    h.s.b = 0;
    void *p = ts4_node_dispatch_8860DCF8(s->owner->heap, 0x40, 4, 2);
    Ts4MsCtl *c = p ? new (p) Ts4MsCtl : 0;
    h.s.ctl = c;
    h.s.off = 0x24;
    return new ((char *)p + 0x24) Ts4MsItem(key, h);
}
