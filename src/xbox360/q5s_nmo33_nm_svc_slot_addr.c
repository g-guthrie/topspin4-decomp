/* q5s nmo33 0x887EAA98 (0xf8, LTCG /Oc, no context): when the resource (+0x1bc) is set and the gate at +0x1dc
 * says ready (vslot 12), look up the service named by +0x1c4, open the handle lbl_880E4B08 through its vslot 10
 * (hidden out-pointer first, flags 1, 0), read the item index (vslot 5) and release the handle through the item
 * owner's vslot 22; return base(+0x204) + index + 0x28, or 0 when not ready.
 * Codegen: one result variable `r = 0` returned on both paths keeps r30 = 0 for the not-ready return
 * (mr r3,r30); the index helper initialises its own 0 before find_service, giving the second li r30,0
 * ahead of the bl. A C out-pointer slot avoids the C++ return-temp copy. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
extern void *ts4_find_service(u32 id);
extern const char lbl_880E4B08[];
typedef struct Q5sNmo33SsHandle Q5sNmo33SsHandle;
typedef struct Q5sNmo33SsOwner Q5sNmo33SsOwner;
typedef struct Q5sNmo33SsOwnerVt { void *s[22]; void (*release)(Q5sNmo33SsOwner *self, Q5sNmo33SsHandle *h); } Q5sNmo33SsOwnerVt;
struct Q5sNmo33SsOwner { Q5sNmo33SsOwnerVt *vt; };
typedef struct Q5sNmo33SsItem Q5sNmo33SsItem;
typedef struct Q5sNmo33SsItemVt { void *s[5]; u32 (*index)(Q5sNmo33SsItem *self); } Q5sNmo33SsItemVt;
struct Q5sNmo33SsItem { Q5sNmo33SsItemVt *vt; Q5sNmo33SsOwner *owner; };
struct Q5sNmo33SsHandle { Q5sNmo33SsItem *p; };
typedef struct Q5sNmo33SsSvc Q5sNmo33SsSvc;
typedef struct Q5sNmo33SsSvcVt { void *s[10]; void (*open)(Q5sNmo33SsHandle *out, Q5sNmo33SsSvc *self, const char *name, int a, int b); } Q5sNmo33SsSvcVt;
struct Q5sNmo33SsSvc { Q5sNmo33SsSvcVt *vt; };
typedef struct Q5sNmo33SsGate Q5sNmo33SsGate;
typedef struct Q5sNmo33SsGateVt { void *s[12]; u8 (*ready)(Q5sNmo33SsGate *self); } Q5sNmo33SsGateVt;
struct Q5sNmo33SsGate { Q5sNmo33SsGateVt *vt; };
typedef struct Q5sNmo33SsSelf {
    char pad0[0x1bc]; void *res; char pad1c0[4]; u32 svc; char pad1c8[0x14];
    Q5sNmo33SsGate gate; char pad1e0[0x24]; u32 base;
} Q5sNmo33SsSelf;
Q_INLINE u32 q5s_nmo33_ss_index_(u32 key)
{
    Q5sNmo33SsHandle h;
    u32 idx = 0;
    Q5sNmo33SsSvc *s = (Q5sNmo33SsSvc *)ts4_find_service(key);
    s->vt->open(&h, s, lbl_880E4B08, 1, 0);
    if (h.p) {
        idx = h.p->vt->index(h.p);
        h.p->owner->vt->release(h.p->owner, &h);
    }
    return idx;
}
u32 ts4_svc_slot_addr_887EAA98(Q5sNmo33SsSelf *self)
{
    u32 r = 0;
    u8 ok = self->res != 0 && self->gate.vt->ready(&self->gate);
    if (ok) {
        r = q5s_nmo33_ss_index_(self->svc);
        r = self->base + r + 0x28;
    }
    return r;
}
