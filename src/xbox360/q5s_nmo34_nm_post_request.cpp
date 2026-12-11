/* Swing_DLL.xex 0x887EC4A8 (0x190, LTCG /Oc): sibling of ts4_pv_post_value_887EC298. Look up the pad record (id or -1). Unless force is set, take the lock at owner+8 and, if the id is already in the active vector at +0x20, complete the caller's status record right away (done flag 1 through a byte temporary, result word 0, signal its event when it owns one) and return. Otherwise build a 0x2C-byte link (0x10-byte control block with no constructor, then the 0x1C-byte item keyed lbl_88C6C1EC) and post it to the session queue. Lever: the result word is stored before the done flag even though the flag temporary is written first (the source stores f4, then copies the flag). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define __SIZE_TYPE__ unsigned int
#else
typedef unsigned long long u64;
#endif

#ifdef _MSC_VER
#define Q5S_NMO34_PR_INLINE static __forceinline
#else
#define Q5S_NMO34_PR_INLINE static inline
#endif

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Q5sNmo34Pr_Lock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5sNmo34Pr_HeapOwner { char pad_000[8]; Q5sNmo34Pr_Lock lock; char pad_00c[0x20]; void *heap; };
struct Q5sNmo34Pr_Self { char pad_000[0x1c]; Q5sNmo34Pr_HeapOwner *owner; char *active; };
struct Q5sNmo34Pr_Rec { char pad[0x10]; int id; };
struct Q5sNmo34Pr_Engine { char pad[0x234]; void *pads; };

/* one-byte flag; the volatile byte keeps the temporary in a stack slot */
struct Q5sNmo34Pr_Flag { volatile u8 v; };
static inline void q5s_nmo34_pr_flag_clear(Q5sNmo34Pr_Flag *d, Q5sNmo34Pr_Flag *tmp) { tmp->v = 0; d->v = tmp->v; }

struct Q5sNmo34Pr_Owner { Q5sNmo34Pr_Flag flag; u8 owns; u8 pad2[2]; u32 f4; u32 event; };

struct Q5sNmo34Pr_Ctl {
    Q5sNmo34Pr_Flag flag;
    u8 pad1[3];
    Q5sNmo34Pr_Owner *owner;
    int value;
    u32 fc;
};

#pragma pack(push, 4)
union Q5sNmo34Pr_Ref {
    struct { u32 off; Q5sNmo34Pr_Ctl *ctl; } s;
    u64 q;
};
union Q5sNmo34Pr_Pair {
    struct { u32 a; u32 b; } s;
    u64 q;
};
struct Q5sNmo34Pr_Item {
    u32 key;
    Q5sNmo34Pr_Ref ref;
    Q5sNmo34Pr_Pair extra;
    u32 f14;
    u8 f18;
    Q5sNmo34Pr_Item(u32 k, const Q5sNmo34Pr_Ref &r, const Q5sNmo34Pr_Pair &e) : key(k), f14(0), f18(0)
    {
        ref.q = r.q;
        extra.q = e.q;
    }
};
#pragma pack(pop)

extern "C" {
extern Q5sNmo34Pr_Engine *lbl_88D45B1C;
extern u32 lbl_88C6C1EC;
u8 ts4_vec_contains_887E9C10(char *self, u32 v);
void ts4_if_call_seq_NtSetEvent_8857C1F8(u32 h);
Q5sNmo34Pr_Rec *ts4_pad_record_find_88614938(void *pads, u32 id);
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
void ts4_loop_get_u32_off8_8861DDB0(void *queue, Q5sNmo34Pr_Item *link);
}

Q5S_NMO34_PR_INLINE Q5sNmo34Pr_Item *q5s_nmo34_pr_make(Q5sNmo34Pr_Self *s, u32 key, int value, Q5sNmo34Pr_Owner *owner)
{
    Q5sNmo34Pr_Flag z;
    Q5sNmo34Pr_Ref h;
    Q5sNmo34Pr_Pair e;
    e.s.a = 0;
    e.s.b = 0;
    void *p = ts4_node_dispatch_8860DCF8(s->owner->heap, 0x2c, 4, 2);
    h.s.ctl = (Q5sNmo34Pr_Ctl *)p;
    h.s.off = 0x10;
    Q5sNmo34Pr_Item *it = new ((char *)p + 0x10) Q5sNmo34Pr_Item(key, h, e);
    Q5sNmo34Pr_Ctl *ctl = it->ref.s.ctl;
    ctl->owner = owner;
    ctl->value = value;
    ctl->fc = 0;
    q5s_nmo34_pr_flag_clear(&ctl->flag, &z);
    if (owner) {
        owner->f4 = 0;
        q5s_nmo34_pr_flag_clear(&owner->flag, &z);
    }
    return it;
}

extern "C" void ts4_post_request_887EC4A8(Q5sNmo34Pr_Self *self, Q5sNmo34Pr_Owner *owner, u32 pad, u8 force)
{
    Q5sNmo34Pr_Rec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    int id = rec ? rec->id : -1;
    if (!force) {
        Q5sNmo34Pr_Lock *lk = &self->owner->lock;
        lk->lock();
        if (ts4_vec_contains_887E9C10(self->active, id) == 1) {
            if (owner) {
                Q5sNmo34Pr_Flag z;
                z.v = 1;
                owner->f4 = 0;
                owner->flag.v = z.v;
                if (owner->owns == 1)
                    ts4_if_call_seq_NtSetEvent_8857C1F8(owner->event);
            }
            lk->unlock();
            return;
        }
        lk->unlock();
    }
    Q5sNmo34Pr_Item *link = q5s_nmo34_pr_make(self, lbl_88C6C1EC, id, owner);
    ts4_loop_get_u32_off8_8861DDB0(self->owner, link);
}
