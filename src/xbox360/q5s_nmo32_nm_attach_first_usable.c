/* q5s nmo32 0x887E6FE8: attach the first usable entry. Walk the self-relative 0x34-byte entry table at
 * blk(+0xa8)+0x20c; the first entry whose rel link is usable (the 887E1748 test, inlined: empty link, empty
 * inner link, or fn_886328B0 accepts the target) has its key (+0x18) taken and attached through
 * ts4_take_pending_key_attach_887E6F68; returns whether that gave an entry, 0 when none is usable.
 * LTCG route, /Oc, no context. Codegen: `return 0 != call(...)` gives the `addi r11,r3,0; subic; subfe`
 * form (`call(...) != 0` drops the addi); begin before end with a volatile header offset. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
typedef struct NmoPa_Rel { int off; } NmoPa_Rel;
typedef struct NmoPa_Ent { NmoPa_Rel rel; char pad[0x18 - 4]; u32 key; char p1[0x34 - 0x1c]; } NmoPa_Ent;
struct NmoPa_Hdr { volatile int off; u32 count; };
struct NmoPa_Blk { char pad[0x20c]; struct NmoPa_Hdr hdr; };
typedef struct NmoPa_Self { char pad[0xa8]; struct NmoPa_Blk *blk; } NmoPa_Self;
extern u8 fn_886328B0(void *p);
extern void *ts4_take_pending_key_attach_887E6F68(NmoPa_Self *self, u32 *key);
Q_INLINE char *nmopa_begin(struct NmoPa_Hdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
Q_INLINE char *nmopa_end(struct NmoPa_Hdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
Q_INLINE u8 nmopa_inner(NmoPa_Rel *s)
{
    NmoPa_Rel *p = (NmoPa_Rel *)((char *)s + s->off);
    u8 ok = 1;
    if (p->off != -1)
        ok = fn_886328B0((char *)p + p->off);
    return ok;
}
Q_INLINE u8 nmopa_valid(NmoPa_Rel *s)
{
    return s->off == -1 || nmopa_inner(s);
}
u8 ts4_attach_first_usable_887E6FE8(NmoPa_Self *self)
{
    struct NmoPa_Hdr *h = &self->blk->hdr;
    NmoPa_Ent *it = (NmoPa_Ent *)nmopa_begin(h);
    NmoPa_Ent *end = (NmoPa_Ent *)nmopa_end(h, 0x34);
    for (; it != end; it++) {
        if (nmopa_valid(&it->rel))
            return 0 != ts4_take_pending_key_attach_887E6F68(self, &it->key);
    }
    return 0;
}
