/* q5s nmo33 0x887EBAF8 (0x1a0, LTCG /Oc, no context): save the service slot block to a stream.
 * Gets the slot address via ts4_svc_slot_addr_887EAA98; when the resource (+0x1bc) is set, the gate (+0x1dc)
 * is ready and the address is non-zero, opens the lbl_880E4B08 handle on the service named by +0x1c4, reads
 * the payload size (item vslot 5), writes a 0x14-byte header {res, 0x14, base+0x14, base+0x28, size} through
 * the stream's vslot 4, lets ts4_svc_gate_save_88925640 serialise the gate, then (handle open) allocates a size-byte buffer
 * from lbl_88D45B38, reads the payload into it (item vslot 1), writes it, releases the handle (owner vslot 22)
 * and frees the buffer.  Returns the slot address.
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
extern void *ts4_find_service(u32 id);
extern const char lbl_880E4B08[];
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void ts4_registry_dispatch_888860A0(void *p);
typedef struct Q5sNmo33SwHandle Q5sNmo33SwHandle;
typedef struct Q5sNmo33SwOwner Q5sNmo33SwOwner;
typedef struct Q5sNmo33SwOwnerVt { void *s[22]; void (*release)(Q5sNmo33SwOwner *self, Q5sNmo33SwHandle *h); } Q5sNmo33SwOwnerVt;
struct Q5sNmo33SwOwner { Q5sNmo33SwOwnerVt *vt; };
typedef struct Q5sNmo33SwItem Q5sNmo33SwItem;
typedef struct Q5sNmo33SwItemVt {
    void *s0;
    void (*read)(Q5sNmo33SwItem *self, void *buf, u32 size);
    void *s2[3];
    u32 (*size)(Q5sNmo33SwItem *self);
} Q5sNmo33SwItemVt;
struct Q5sNmo33SwItem { Q5sNmo33SwItemVt *vt; Q5sNmo33SwOwner *owner; };
struct Q5sNmo33SwHandle { Q5sNmo33SwItem *p; };
typedef struct Q5sNmo33SwSvc Q5sNmo33SwSvc;
typedef struct Q5sNmo33SwSvcVt { void *s[10]; void (*open)(Q5sNmo33SwHandle *out, Q5sNmo33SwSvc *self, const char *name, int a, int b); } Q5sNmo33SwSvcVt;
struct Q5sNmo33SwSvc { Q5sNmo33SwSvcVt *vt; };
typedef struct Q5sNmo33SwGate Q5sNmo33SwGate;
typedef struct Q5sNmo33SwGateVt { void *s[12]; u8 (*ready)(Q5sNmo33SwGate *self); } Q5sNmo33SwGateVt;
struct Q5sNmo33SwGate { Q5sNmo33SwGateVt *vt; };
typedef struct Q5sNmo33SwStream Q5sNmo33SwStream;
typedef struct Q5sNmo33SwStreamVt { void *s[4]; void (*write)(Q5sNmo33SwStream *self, const void *buf, u32 size); } Q5sNmo33SwStreamVt;
struct Q5sNmo33SwStream { Q5sNmo33SwStreamVt *vt; };
typedef struct Q5sNmo33SwHeader { void *res; u32 hdr_size; u32 a; u32 b; u32 size; } Q5sNmo33SwHeader;
typedef struct Q5sNmo33SwSelf {
    char pad0[0x1bc]; void *res; char pad1c0[4]; u32 svc; char pad1c8[0x14];
    Q5sNmo33SwGate gate; char pad1e0[0x24]; u32 base;
} Q5sNmo33SwSelf;
extern u32 ts4_svc_slot_addr_887EAA98(Q5sNmo33SwSelf *self);
extern void ts4_svc_gate_save_88925640(Q5sNmo33SwGate *gate, Q5sNmo33SwStream *s);

u32 ts4_svc_slot_save_887EBAF8(Q5sNmo33SwSelf *self, Q5sNmo33SwStream *out)
{
    u32 r = ts4_svc_slot_addr_887EAA98(self);
    u8 ok = self->res != 0 && self->gate.vt->ready(&self->gate);
    if (ok && r) {
        Q5sNmo33SwHandle h;
        Q5sNmo33SwHeader hd;
        u32 size = 0;
        Q5sNmo33SwSvc *s = (Q5sNmo33SwSvc *)ts4_find_service(self->svc);
        u32 a;
        s->vt->open(&h, s, lbl_880E4B08, 1, 0);
        if (h.p)
            size = h.p->vt->size(h.p);
        a = self->base + 0x14;
        hd.res = self->res;
        hd.hdr_size = 0x14;
        hd.a = a;
        hd.b = a + 0x14;
        hd.size = size;
        out->vt->write(out, &hd, 0x14);
        ts4_svc_gate_save_88925640(&self->gate, out);
        if (h.p) {
            void *buf = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 1, 0, 0);
            h.p->vt->read(h.p, buf, size);
            out->vt->write(out, buf, size);
            h.p->owner->vt->release(h.p->owner, &h);
            ts4_registry_dispatch_888860A0(buf);
        }
    }
    return r;
}
