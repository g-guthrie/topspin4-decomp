/* Swing_DLL.xex 0x887E2FE8: walk the self-relative 0x14-byte table at +0x4 and return the first entry whose
 * fn_887E2770 tag has type 0x5E1C87F3, else 0. Key form: header pointer held in a local (direct &self->hdr per
 * helper call swaps the add operands). fn_ name kept: fk2_006.c calls it by that name. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
struct NmoTf_Hdr { int off; u32 count; };
struct NmoTf_Ent { char pad[0x14]; };
struct NmoTf_Tag { char pad[4]; u32 type; };
struct NmoTf_Obj { char pad[4]; struct NmoTf_Hdr hdr; };
extern struct NmoTf_Tag *fn_887E2770(struct NmoTf_Ent *e);
Q_INLINE char *nmotf_begin(struct NmoTf_Hdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
Q_INLINE char *nmotf_end(struct NmoTf_Hdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
struct NmoTf_Ent *fn_887E2FE8(struct NmoTf_Obj *self)
{
    struct NmoTf_Hdr *h = &self->hdr;
    struct NmoTf_Ent *it = (struct NmoTf_Ent *)nmotf_begin(h);
    struct NmoTf_Ent *end = (struct NmoTf_Ent *)nmotf_end(h, sizeof(struct NmoTf_Ent));
    for (; it != end; it++) {
        struct NmoTf_Tag *t = fn_887E2770(it);
        if (t && t->type == 0x5E1C87F3)
            return it;
    }
    return 0;
}
