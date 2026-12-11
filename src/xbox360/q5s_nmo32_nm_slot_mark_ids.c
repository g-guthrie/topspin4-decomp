/* 0x887D00B0: clear the manager's 4-byte mark table, then for every slot of its self-relative 0xb4-byte table with both the +0x75 and +0x96 flags set, mark table[slot id] and report 1; otherwise return the old +0x303 byte. LTCG route, /Oc. Key form: end computed before begin (hs3_i.c helper pair). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
struct NmoMk_Hdr { volatile int off; u32 count; };
struct NmoMk_Blk { char pad[0x1c0]; struct NmoMk_Hdr hdr; };
struct NmoMk_Slot { char pad[0x60]; int id; char p2[0x75 - 0x64]; u8 b75; char p3[0x96 - 0x76]; u8 b96; char p4[0xb4 - 0x97]; };
struct NmoMk_Mgr { char pad[0x40]; u8 marks[4]; char p1[0xa8 - 0x44]; struct NmoMk_Blk *blk; char p2[0x303 - 0xac]; u8 b303; };
extern void *ts4_memset(void *dst, int c, u32 n);
Q_INLINE char *nmomk_begin(struct NmoMk_Hdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
Q_INLINE char *nmomk_end(struct NmoMk_Hdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
u8 ts4_mgr_mark_flagged_slot_ids_887D00B0(struct NmoMk_Mgr *self)
{
    u8 result = self->b303;
    struct NmoMk_Hdr *h;
    struct NmoMk_Slot *it, *end;
    ts4_memset(self->marks, 0, 4);
    h = &self->blk->hdr;
    end = (struct NmoMk_Slot *)nmomk_end(h, 0xb4);
    it = (struct NmoMk_Slot *)nmomk_begin(h);
    for (; it != end; it++) {
        if (it->b75 && it->b96) {
            result = 1;
            self->marks[it->id] = 1;
        }
    }
    return result;
}
