/* Swing_DLL.xex glue 0x887D02A8: set the owner's side, then for every active 0xB4-byte record of the
 * cfg table at +0x1C0 store the mine/other values into val_a/val_b[slot]. The self-relative table header
 * is read through volatile helpers (the target reloads `off` for begin and end, as 0x887D0468). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct GlueSideKey {           /* +0x64 in GlueSideRec */
    int side;                  /* +0x00 */
    char pad04[0x11 - 0x04];
    u8 active;                 /* +0x11 */
    char pad12[0x50 - 0x12];
};
struct GlueSideRec {           /* 0xB4 */
    char pad00[0x60];
    int slot;                  /* +0x60 */
    struct GlueSideKey key;    /* +0x64 */
};
struct GlueRelArray { int off; u32 count; };
struct GlueSideCfg { char pad[0x1c0]; struct GlueRelArray recs; };
struct GlueSideOwner {
    char pad00[0x20];
    u32 val_a[4];              /* +0x20 */
    u32 val_b[4];              /* +0x30 */
    char pad40[0xa8 - 0x40];
    struct GlueSideCfg *cfg;   /* +0xA8 */
    char padac[0x127 - 0xac];
    u8 assigned;               /* +0x127 */
    int side;                  /* +0x128 */
};

static __forceinline struct GlueSideRec *rel_begin(volatile struct GlueRelArray *h)
{
    struct GlueSideRec *r = 0;
    int off = h->off;
    if (off != -1)
        r = (struct GlueSideRec *)((char *)h + off);
    return r;
}
static __forceinline struct GlueSideRec *rel_end(volatile struct GlueRelArray *h)
{
    struct GlueSideRec *r = 0;
    int off = h->off;
    if (off != -1)
        r = (struct GlueSideRec *)((char *)h + (h->count * 0xB4 + off));
    return r;
}

void ts4_glue_assign_side_values_887D02A8(struct GlueSideOwner *self, int side, u32 a_mine, u32 a_other, u32 b_mine, u32 b_other)
{
    volatile struct GlueRelArray *h;
    struct GlueSideRec *it;
    struct GlueSideRec *end;
    self->side = side;
    self->assigned = 1;
    h = &self->cfg->recs;
    it = rel_begin(h);
    end = rel_end(h);
    for (; it != end; it++) {
        if (it->key.active) {
            u32 va = it->key.side == self->side ? a_mine : a_other;
            u32 vb = it->key.side == self->side ? b_mine : b_other;
            self->val_a[it->slot] = va;
            self->val_b[it->slot] = vb;
        }
    }
}
