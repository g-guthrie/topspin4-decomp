/* nmo34 2026-12-03: nearmiss 14 off. Swing_DLL.xex 0x887E3420 (LTCG /Oc): walk the 0xb4-byte slots of the self-relative vector at
 * blk+0x1c0; for each active slot count it, set is_main (+0x77) to (entry type == 0x64A3FAF1) for its 32-byte table entry at
 * tab+0x214, copy obj bytes +0xf9/+0xfa and words +0xe0/+0xf0, and map obj->kind to a mode constant at +0xb0; then the summary
 * flags and ts4_slot_mode_set_887E2810(modes, count).
 * Blocker: register rotation only (r8/r9/r10) in the entry/copy block at 887E34E4-887E3518; the instructions and order match.
 * Tried without effect: no e local, e after o, a (u8) cast, a type temp, flag negation forms, C++ bool, K == e->type vs
 * e->type == K, (char)(K == e->type), a ?: 1 : 0 form, a block-scoped u32 type local (all 14 off); inlining the table
 * accessor into the comparison without e gives 65 off. The permuter (targeted, 600 s) found nothing below 14.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_mgr_classify_slots_887E3420=0x887E3420 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_RS_INLINE static __forceinline
#else
#define Q5S_NMO34_RS_INLINE static inline
#endif
typedef struct Q5sNmo34RsHdr { volatile int off; u32 count; } Q5sNmo34RsHdr;
typedef struct Q5sNmo34RsObj {
    u8 pad0[0xe0];
    u32 fe0;
    u32 pade4;
    u32 kind;               /* +0xe8 */
    u32 padec;
    u32 ff0;
    u8 padf4[5];
    u8 bf9, bfa;
} Q5sNmo34RsObj;
typedef struct Q5sNmo34RsEnt { u8 pad0[0x18]; u32 type; u8 pad1c[4]; } Q5sNmo34RsEnt;
typedef struct Q5sNmo34RsSlot {
    u8 pad0[0x2c];
    Q5sNmo34RsObj *obj;     /* +0x2c */
    u8 pad30[0x30];
    u32 idx;                /* +0x60 */
    u8 pad64[0x11];
    u8 active;              /* +0x75 */
    u8 pad76;
    u8 is_main;             /* +0x77 */
    u8 pad78[0x28];
    u32 fa0, fa4;           /* +0xa0 */
    u8 ba8, ba9;            /* +0xa8 */
    u8 padaa[6];
    u32 mode;               /* +0xb0 */
} Q5sNmo34RsSlot;
typedef struct Q5sNmo34RsBlk { u8 pad0[0x1c0]; Q5sNmo34RsHdr hdr; u8 pad1c8[0x80]; u8 b248, b249; } Q5sNmo34RsBlk;
typedef struct Q5sNmo34RsTab { u8 pad0[0x214]; Q5sNmo34RsHdr hdr; } Q5sNmo34RsTab;
typedef struct Q5sNmo34RsMgr {
    u8 pad0[0xa8];
    Q5sNmo34RsBlk *blk;     /* +0xa8 */
    u8 padac[0x4c];
    void *modes;            /* +0xf8 */
    u8 padfc[8];
    Q5sNmo34RsTab *tab;     /* +0x104 */
} Q5sNmo34RsMgr;
extern void ts4_slot_mode_set_887E2810(void *modes, u32 count);
Q5S_NMO34_RS_INLINE char *q5s_nmo34_rs_begin(Q5sNmo34RsHdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
Q5S_NMO34_RS_INLINE char *q5s_nmo34_rs_end(Q5sNmo34RsHdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
Q5S_NMO34_RS_INLINE Q5sNmo34RsEnt *q5s_nmo34_rs_at(Q5sNmo34RsHdr *h, u32 i)
{
    return (Q5sNmo34RsEnt *)((char *)h + (i * 32 + h->off));
}
void ts4_mgr_classify_slots_887E3420(Q5sNmo34RsMgr *self)
{
    u8 any_main = 0;
    u8 any_other = 0;
    Q5sNmo34RsHdr *h = &self->blk->hdr;
    Q5sNmo34RsSlot *it = (Q5sNmo34RsSlot *)q5s_nmo34_rs_begin(h);
    Q5sNmo34RsSlot *end = (Q5sNmo34RsSlot *)q5s_nmo34_rs_end(h, 0xb4);
    u32 count = 0;
    for (; it != end; it++) {
        if (it->active) {
            Q5sNmo34RsObj *o;
            Q5sNmo34RsEnt *e;
            count++;
            e = q5s_nmo34_rs_at(&self->tab->hdr, it->idx);
            o = it->obj;
            it->is_main = 0x64A3FAF1 == e->type;
            it->ba8 = o->bf9;
            it->ba9 = o->bfa;
            it->fa0 = o->fe0;
            it->fa4 = o->ff0;
            switch (o->kind) {
            case 0: it->mode = 0x5A362D8C; break;
            case 1: it->mode = 0xB484C517; break;
            case 2: it->mode = 0xC1DF4081; break;
            case 3: it->mode = 0xA172EF26; break;
            case 4: it->mode = 0x1DFB5824; break;
            default: it->mode = 0xC1DF4081; break;
            }
            if (it->fa0 == 0x3583143C)
                any_main = 1;
            else
                any_other = 1;
        }
    }
    self->blk->b248 = 0 == any_other;
    self->blk->b249 = 0 == any_main;
    ts4_slot_mode_set_887E2810(self->modes, count);
}
