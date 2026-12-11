/* 0x887E1748: true when the self-relative link at +0 is empty (-1), or when the linked record's own link is empty,
 * or when fn_886328B0 accepts the record it points to. LTCG route, /Oc. Key form: `off == -1 || inner(s)` with the
 * inner check (u8 ok = 1 default) in an inline helper, giving the shared li 1 / clrlwi result block. */
#ifndef _MSC_VER
#define __inline inline
#endif
typedef unsigned char u8;
typedef struct NmoRv_Rel { int off; } NmoRv_Rel;
extern u8 fn_886328B0(void *p);
static __inline u8 nmorv_inner(NmoRv_Rel *s)
{
    NmoRv_Rel *p = (NmoRv_Rel *)((char *)s + s->off);
    u8 ok = 1;
    if (p->off != -1)
        ok = fn_886328B0((char *)p + p->off);
    return ok;
}
u8 ts4_rel_chain_valid_887E1748(NmoRv_Rel *s)
{
    return s->off == -1 || nmorv_inner(s);
}
