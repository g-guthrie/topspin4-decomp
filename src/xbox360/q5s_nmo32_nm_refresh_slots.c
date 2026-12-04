/* q5s nmo32 0x887E4120: refresh the manager's slots. Walk the self-relative 0xb4-byte slot table at
 * blk(+0xa8)+0x1c0, clearing each slot's +0x75 flag and running fn_887E24B8 on the slots the grid
 * locator (ts4_glue_grid_locate_887CEF00) accepts; then call fn_886A6860 on every pointer in the
 * list(+0xb8) vector [+0x78, +0x7c), and finish with fn_887D97C8 and fn_887E3420.
 * LTCG route, /Oc, no context. Codegen: begin before end (volatile off, slot_mark_ids helper pair). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
struct NmoRs_Hdr { volatile int off; u32 count; };
struct NmoRs_Blk { char pad[0x1c0]; struct NmoRs_Hdr hdr; };
struct NmoRs_Slot { char pad[0x75]; u8 b75; char p4[0xb4 - 0x76]; };
struct NmoRs_List { char pad[0x78]; void **begin; void **end; };
struct NmoRs_Mgr { char pad[0xa8]; struct NmoRs_Blk *blk; char p1[0xb8 - 0xac]; struct NmoRs_List *list; };
extern int ts4_glue_grid_locate_887CEF00(struct NmoRs_Mgr *self, struct NmoRs_Slot *q);
extern void fn_887E24B8(struct NmoRs_Slot *s);
extern void fn_886A6860(void *p);
extern void fn_887D97C8(struct NmoRs_Mgr *self);
extern void fn_887E3420(struct NmoRs_Mgr *self);
Q_INLINE char *nmors_begin(struct NmoRs_Hdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
Q_INLINE char *nmors_end(struct NmoRs_Hdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
void ts4_mgr_refresh_slots_887E4120(struct NmoRs_Mgr *self)
{
    struct NmoRs_Hdr *h = &self->blk->hdr;
    struct NmoRs_Slot *it = (struct NmoRs_Slot *)nmors_begin(h);
    struct NmoRs_Slot *end = (struct NmoRs_Slot *)nmors_end(h, 0xb4);
    void **p, **e;
    for (; it != end; it++) {
        it->b75 = 0;
        if ((u8)ts4_glue_grid_locate_887CEF00(self, it))
            fn_887E24B8(it);
    }
    e = self->list->end;
    for (p = self->list->begin; p != e; p++)
        fn_886A6860(*p);
    fn_887D97C8(self);
    fn_887E3420(self);
}
