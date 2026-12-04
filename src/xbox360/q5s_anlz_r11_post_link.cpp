/* q5s anlz: build a shared link (0x14-byte control block plus a 0x1C-byte item) for a pad
 * record, store one value in the control block and post it to the session queue. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define __SIZE_TYPE__ unsigned int
#else
typedef unsigned long long u64;
#endif

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Q5sAnlzPl_HeapOwner { char pad_000[0x2c]; void *heap; };
struct Q5sAnlzPl_Self { char pad_000[0x1c]; Q5sAnlzPl_HeapOwner *owner; };
struct Q5sAnlzPl_Rec { char pad[0x10]; int id; };
struct Q5sAnlzPl_Engine { char pad[0x234]; void *pads; };

/* one-byte flag; the volatile byte keeps the temporary in a stack slot */
struct Q5sAnlzPl_Flag { volatile u8 v; };
static inline void q5s_anlz_pl_flag_clear(Q5sAnlzPl_Flag *d, Q5sAnlzPl_Flag *tmp) { tmp->v = 0; d->v = tmp->v; }

struct Q5sAnlzPl_Owner { Q5sAnlzPl_Flag flag; u8 pad1[3]; u32 f4; };

struct Q5sAnlzPl_Ctl {
    Q5sAnlzPl_Flag flag;
    u8 pad1[3];
    Q5sAnlzPl_Owner *owner;
    int value;
    u32 fc;
    u32 f10;
};

#pragma pack(push, 4)
union Q5sAnlzPl_Ref {
    struct { u32 off; Q5sAnlzPl_Ctl *ctl; } s;
    u64 q;
};
union Q5sAnlzPl_Pair {
    struct { u32 a; u32 b; } s;
    u64 q;
};
struct Q5sAnlzPl_Item {
    u32 key;
    Q5sAnlzPl_Ref ref;
    Q5sAnlzPl_Pair extra;
    u32 f14;
    u8 f18;
    Q5sAnlzPl_Item(u32 k, const Q5sAnlzPl_Ref &r, const Q5sAnlzPl_Pair &e) : key(k), f14(0), f18(0)
    {
        ref.q = r.q;
        extra.q = e.q;
    }
};
#pragma pack(pop)

extern "C" {
extern Q5sAnlzPl_Engine *lbl_88D45B1C;
extern u32 lbl_88C6C1F8;
Q5sAnlzPl_Rec *ts4_pad_record_find_88614938(void *pads, u32 id);
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
void ts4_loop_get_u32_off8_8861DDB0(void *queue, Q5sAnlzPl_Item *link);
}

static inline Q5sAnlzPl_Item *q5s_anlz_pl_make(Q5sAnlzPl_Self *s, u32 key, int value, Q5sAnlzPl_Owner *owner)
{
    Q5sAnlzPl_Flag z;
    Q5sAnlzPl_Ref h;
    Q5sAnlzPl_Pair e;
    e.s.a = 0;
    e.s.b = 0;
    void *p = ts4_node_dispatch_8860DCF8(s->owner->heap, 0x30, 4, 2);
    h.s.ctl = (Q5sAnlzPl_Ctl *)p;
    h.s.off = 0x14;
    Q5sAnlzPl_Item *it = new ((char *)p + 0x14) Q5sAnlzPl_Item(key, h, e);
    Q5sAnlzPl_Ctl *ctl = it->ref.s.ctl;
    ctl->owner = owner;
    ctl->value = value;
    ctl->fc = 0;
    q5s_anlz_pl_flag_clear(&ctl->flag, &z);
    if (owner) {
        owner->f4 = 0;
        q5s_anlz_pl_flag_clear(&owner->flag, &z);
    }
    return it;
}

/* 0x887EC3B0 */
extern "C" void ts4_anlz_post_link_887EC3B0(Q5sAnlzPl_Self *self, Q5sAnlzPl_Owner *owner, u32 value, u32 pad)
{
    Q5sAnlzPl_Rec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    Q5sAnlzPl_Item *link = q5s_anlz_pl_make(self, lbl_88C6C1F8, rec ? rec->id : -1, owner);
    link->ref.s.ctl->f10 = value;
    ts4_loop_get_u32_off8_8861DDB0(self->owner, link);
}
