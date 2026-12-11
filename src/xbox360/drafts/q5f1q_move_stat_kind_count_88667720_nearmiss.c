/* nearmiss: 8 off (plain /Oc; perm best 8, 259 candidates); blocker: operand order and association of
 * the adds that form the self-relative stat element address differ per case in the target (cases 1/5
 * reload the offset, cases 2/3/4 keep an `mr` copy). The read and the write must be two accessor calls
 * (`x->c++` folds them: 90 off). The per-case shape is not local: changing one case's statement form
 * changes the others (24 uniform forms: best 8; per-case hill climb over 6 statement forms x 2 accessors
 * read/write: best 13). Accessor expression spelling alone (8 forms) changes nothing.
 * Swing_DLL.xex 0x88667720 (move): bump one shot-kind counter in the player's stat record. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Stat { char pad[0xa8]; u32 c_a8; u32 c_ac; u32 c_b0; u32 c_b4; u32 c_b8; char padbc[0x78]; } Stat;
typedef struct StatRel { int off; } StatRel;
typedef struct Bank { char pad[0x5c]; StatRel stats; } Bank;
typedef struct Info { char pad[0x16c]; u32 result; char pad170[4]; u32 kind; char pad178[0x25]; u8 locked; } Info;
typedef struct Player { char pad[0x28]; u32 stat_index; } Player;
typedef struct Shot { char pad[0x4c]; Player *player; } Shot;
typedef struct Self { char pad[0x20]; Info *info; char pad24[4]; Bank *bank; } Self;
static __inline Stat *stat_g(StatRel *r, u32 i) { int o = r->off; return (Stat *)((char *)r + o) + i; }
static __inline Stat *stat_at(StatRel *r, u32 i) { return (Stat *)((char *)r + r->off) + i; }

void fn_88667720(Self *self, Shot *shot)
{
    Info *info = self->info;
    u32 idx = shot->player->stat_index;
    u32 kind = info->kind;
    if (kind == 0x990377A5) {
        { u32 v = stat_g(&self->bank->stats, idx)->c_b8; stat_g(&self->bank->stats, idx)->c_b8 = v + 1; }
        return;
    }
    if (kind == 0xC718DAAA) {
        { u32 v = stat_g(&self->bank->stats, idx)->c_b4; stat_g(&self->bank->stats, idx)->c_b4 = v + 1; }
        return;
    }
    if (info->locked)
        return;
    if (info->result == 0x2E20A34E)
        return;
    if (kind == 0xFC6F57A1) {
        { u32 v = stat_g(&self->bank->stats, idx)->c_ac; stat_g(&self->bank->stats, idx)->c_ac = v + 1; }
    } else if (kind == 0xD9FA1B37) {
        { u32 v = stat_g(&self->bank->stats, idx)->c_a8; stat_g(&self->bank->stats, idx)->c_a8 = v + 1; }
    } else if (kind == 0xF578057A) {
        { u32 v = stat_g(&self->bank->stats, idx)->c_b0; stat_g(&self->bank->stats, idx)->c_b0 = v + 1; }
    }
}
