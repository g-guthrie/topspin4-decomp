/* Swing_DLL.xex 0x887EC298 (0x118, LTCG): sibling of ts4_anlz_post_link_887EC3B0. Build a shared link (0x18-byte control block whose ctor clears +0x10, plus a 0x1C-byte item keyed lbl_88C6C200) for the pad record of pad (id or -1) and owner, store *value and extra in the control block's +0x10/+0x14 and post the link to the session queue. Levers: the placement-new result goes through a local before h.s.ctl (stores after the null-check join); make is __forceinline (the control-block ctor pushes it over the inline budget); the control-block pointer is cached for the last two stores, and both fields are volatile to keep the stores in source order. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define __SIZE_TYPE__ unsigned int
#else
typedef unsigned long long u64;
#endif

#ifdef _MSC_VER
#define Q5S_NMO34_PV_INLINE static __forceinline
#else
#define Q5S_NMO34_PV_INLINE static inline
#endif

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Q5sNmo34Pv_HeapOwner { char pad_000[0x2c]; void *heap; };
struct Q5sNmo34Pv_Self { char pad_000[0x1c]; Q5sNmo34Pv_HeapOwner *owner; };
struct Q5sNmo34Pv_Rec { char pad[0x10]; int id; };
struct Q5sNmo34Pv_Engine { char pad[0x234]; void *pads; };

/* one-byte flag; the volatile byte keeps the temporary in a stack slot */
struct Q5sNmo34Pv_Flag { volatile u8 v; };
static inline void q5s_nmo34_pv_flag_clear(Q5sNmo34Pv_Flag *d, Q5sNmo34Pv_Flag *tmp) { tmp->v = 0; d->v = tmp->v; }

struct Q5sNmo34Pv_Owner { Q5sNmo34Pv_Flag flag; u8 pad1[3]; u32 f4; };

struct Q5sNmo34Pv_Ctl {
    Q5sNmo34Pv_Flag flag;
    u8 pad1[3];
    Q5sNmo34Pv_Owner *owner;
    int value;
    u32 fc;
    volatile u32 f10;
    volatile u32 f14;
    Q5sNmo34Pv_Ctl() : f10(0) {}
};

#pragma pack(push, 4)
union Q5sNmo34Pv_Ref {
    struct { u32 off; Q5sNmo34Pv_Ctl *ctl; } s;
    u64 q;
};
union Q5sNmo34Pv_Pair {
    struct { u32 a; u32 b; } s;
    u64 q;
};
struct Q5sNmo34Pv_Item {
    u32 key;
    Q5sNmo34Pv_Ref ref;
    Q5sNmo34Pv_Pair extra;
    u32 f14;
    u8 f18;
    Q5sNmo34Pv_Item(u32 k, const Q5sNmo34Pv_Ref &r, const Q5sNmo34Pv_Pair &e) : key(k), f14(0), f18(0)
    {
        ref.q = r.q;
        extra.q = e.q;
    }
};
#pragma pack(pop)

extern "C" {
extern Q5sNmo34Pv_Engine *lbl_88D45B1C;
extern u32 lbl_88C6C200;
Q5sNmo34Pv_Rec *ts4_pad_record_find_88614938(void *pads, u32 id);
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
void ts4_loop_get_u32_off8_8861DDB0(void *queue, Q5sNmo34Pv_Item *link);
}

Q5S_NMO34_PV_INLINE Q5sNmo34Pv_Item *q5s_nmo34_pv_make(Q5sNmo34Pv_Self *s, u32 key, int value, Q5sNmo34Pv_Owner *owner)
{
    Q5sNmo34Pv_Flag z;
    Q5sNmo34Pv_Ref h;
    Q5sNmo34Pv_Pair e;
    e.s.a = 0;
    e.s.b = 0;
    void *p = ts4_node_dispatch_8860DCF8(s->owner->heap, 0x34, 4, 2);
    Q5sNmo34Pv_Ctl *c = new (p) Q5sNmo34Pv_Ctl;
    h.s.ctl = c;
    h.s.off = 0x18;
    Q5sNmo34Pv_Item *it = new ((char *)p + 0x18) Q5sNmo34Pv_Item(key, h, e);
    Q5sNmo34Pv_Ctl *ctl = it->ref.s.ctl;
    ctl->owner = owner;
    ctl->value = value;
    ctl->fc = 0;
    q5s_nmo34_pv_flag_clear(&ctl->flag, &z);
    if (owner) {
        owner->f4 = 0;
        q5s_nmo34_pv_flag_clear(&owner->flag, &z);
    }
    return it;
}

extern "C" void ts4_pv_post_value_887EC298(Q5sNmo34Pv_Self *self, Q5sNmo34Pv_Owner *owner, u32 pad, const u32 *value, u32 extra)
{
    Q5sNmo34Pv_Rec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    Q5sNmo34Pv_Item *link = q5s_nmo34_pv_make(self, lbl_88C6C200, rec ? rec->id : -1, owner);
    Q5sNmo34Pv_Ctl *c = link->ref.s.ctl;
    c->f10 = *value;
    c->f14 = extra;
    ts4_loop_get_u32_off8_8861DDB0(self->owner, link);
}
