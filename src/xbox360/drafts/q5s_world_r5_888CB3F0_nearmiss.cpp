/* nmo6 2026-12-02: rec() as (Rec*)base()+i, &[i], blk+(mul+rel), blk+mul+rel, int mul: 4 or 34 off; a separate else-branch accessor (all three orders) breaks the blk CSE (34); cached Blk *b with a Blk::at() member: 28. */
/* nearmiss: 4 off at +0x7c; blocker: address association of the slot path (target mulli;lwz off;add mul+D;add +off, ours off+mul then +D), OP1 open class (index,base) order. Map: ?reset@Owner@@QAAXI_N@Z=0x888CB3F0 */
typedef unsigned int u32;
extern "C" void ts4_rec_copy_88187900(void *dst, void *src);
struct Rec { char p[0x64]; };
struct Blk { int rel; char p4[8]; int cur;
  char *base() { return (char *)this + rel; } };
struct Owner { char p[0x28]; Blk *blk;
  Rec *rec(u32 i) { Rec *r = 0; if (i < 7) r = (Rec *)(blk->base() + i * 0x64); return r; }
  void reset(u32 slot, bool flag); };
void Owner::reset(u32 slot, bool flag)
{
    Rec *def = (Rec *)(blk->base() + 0x1f4);
    if (slot == 7) {
        for (u32 i = 0; i < 4; i++) ts4_rec_copy_88187900(rec(i), def);
    } else {
        ts4_rec_copy_88187900(rec(slot), def);
    }
    if (blk->cur == (int)slot || slot == 7) {
        blk->cur = -1;
        if (flag) ts4_rec_copy_88187900(blk->base() + 0x1f4, def);
    }
}
