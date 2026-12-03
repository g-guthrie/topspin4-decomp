/* q5s nmo32 0x887EAC80: when the resource (+0x1bc) is set and the interface at +0x1dc is ready (slot 0x30),
 * fetch its object (slot 0x4c, arg 0) and send every 0x10-byte id in that object's self-relative table at +0x48
 * through ts4_named_ids_send_887EAB90. cx40_e.c calls it as fn_887EAC80, so the name stays.
 * LTCG route, /Oc, no context. Codegen: the bool `ok` local gives the li 1 / li 0 / clrlwi block; end before
 * begin on a plain (non-volatile) offset shares one load; `end != it` in the loop guard gives `cmplw r30,r31`. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
typedef struct NmoNs_Iface NmoNs_Iface;
typedef struct NmoNs_Hdr { int off; u32 count; } NmoNs_Hdr;
typedef struct NmoNs_Obj { char pad[0x48]; NmoNs_Hdr ids; } NmoNs_Obj;
typedef struct NmoNs_IfaceVt {
    void *s[12];
    u8 (*ready)(NmoNs_Iface *self);          /* +0x30 */
    void *s34[6];
    NmoNs_Obj *(*get)(NmoNs_Iface *self, int which); /* +0x4c */
} NmoNs_IfaceVt;
struct NmoNs_Iface { NmoNs_IfaceVt *vt; };
typedef struct NmoNs_Self { char pad[0x1bc]; void *res; char pad1c0[0x1dc - 0x1c0]; NmoNs_Iface iface; } NmoNs_Self;
typedef struct NmoNs_Id { u32 w[4]; } NmoNs_Id;
extern void ts4_named_ids_send_887EAB90(NmoNs_Id *id);
Q_INLINE char *nmons_begin(NmoNs_Hdr *h)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off;
    return p;
}
Q_INLINE char *nmons_end(NmoNs_Hdr *h)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off + h->count * 0x10;
    return p;
}
void fn_887EAC80(NmoNs_Self *self)
{
    u8 ok = self->res != 0 && self->iface.vt->ready(&self->iface);
    if (ok) {
        NmoNs_Hdr *h = &self->iface.vt->get(&self->iface, 0)->ids;
        NmoNs_Id *end = (NmoNs_Id *)nmons_end(h);
        NmoNs_Id *it = (NmoNs_Id *)nmons_begin(h);
        for (; end != it; it++)
            ts4_named_ids_send_887EAB90(it);
    }
}
