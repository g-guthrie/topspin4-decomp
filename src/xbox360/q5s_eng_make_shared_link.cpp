/* Engine: make_shared-style allocation of a 0x54-byte node (control block 0x38 bytes plus a
 * 0x1C-byte payload at +0x38), then link the control block to an owner object and a value. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define __SIZE_TYPE__ unsigned int
#else
typedef unsigned long long u64;
#endif

extern "C" void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Ts4MlHeapOwner { char pad_000[0x2c]; void *heap; };
struct Ts4MlSession { char pad_000[0x1c]; Ts4MlHeapOwner *owner; };

/* one-byte flag; the volatile byte keeps the temporary in a stack slot */
struct Ts4MlFlag { volatile u8 v; };
static inline void ts4_ml_flag_clear(Ts4MlFlag *d, Ts4MlFlag *tmp) { tmp->v = 0; d->v = tmp->v; }

struct Ts4MlOwner { Ts4MlFlag flag; u8 pad1[3]; u32 f4; };

struct Ts4MlCtl {
    Ts4MlFlag flag;
    u8 pad1[3];
    Ts4MlOwner *owner;
    u32 value;
    u32 fc;
    u32 f10;
    u32 f14, f18, f1c, f20, f24, f28, f2c, f30;
    u32 f34;
    Ts4MlCtl() : f14(0), f18(0), f1c(0), f20(0), f24(0), f28(0), f2c(0), f30(0) {}
};

#pragma pack(push, 4)
/* {payload offset, control block} reference and two spare words, each copied as one doubleword */
union Ts4MlRef {
    struct { u32 off; Ts4MlCtl *ctl; } s;
    u64 q;
};
union Ts4MlPair {
    struct { u32 a; u32 b; } s;
    u64 q;
};
struct Ts4MlItem {
    u32 key;
    Ts4MlRef ref;
    Ts4MlPair extra;
    u32 f14;
    u8 f18;
    Ts4MlItem(u32 k, const Ts4MlRef &r, const Ts4MlPair &e) : key(k), f14(0), f18(0)
    {
        ref.q = r.q;
        extra.q = e.q;
    }
};
#pragma pack(pop)

/* 0x881B9B60 */
extern "C" Ts4MlItem *ts4_make_shared_link_881B9B60(Ts4MlSession *s, u32 key, u32 value, Ts4MlOwner *owner)
{
    Ts4MlFlag z;
    Ts4MlRef h;
    Ts4MlPair e;
    e.s.a = 0;
    e.s.b = 0;
    void *p = ts4_node_dispatch_8860DCF8(s->owner->heap, 0x54, 4, 2);
    Ts4MlCtl *c = p ? new (p) Ts4MlCtl : 0;
    h.s.ctl = c;
    h.s.off = 0x38;
    Ts4MlItem *it = new ((char *)p + 0x38) Ts4MlItem(key, h, e);
    Ts4MlCtl *ctl = it->ref.s.ctl;
    ctl->owner = owner;
    ctl->value = value;
    ctl->fc = 0;
    ts4_ml_flag_clear(&ctl->flag, &z);
    if (owner) {
        owner->f4 = 0;
        ts4_ml_flag_clear(&owner->flag, &z);
    }
    return it;
}
