/* nearmiss: 41 off, all from ONE missing instruction: the target keeps `addi r9,r11,0x80` (the shot info sub-object,
 * state+0x80) before the active test and reads result/stat_index/kind at 0x64/0x110/0x5c(r9); every form here folds
 * the offsets into the state base (0xe4/0x190/0xdc(r11)). Everything else (idx read before the result test, the
 * named Rel base for the stat array, the dead counter addi) is reproduced. Tried: plain local, (u32) cast, forceinline
 * helper taking the info pointer, derived-address hash_is(&info->kind) and stat_slot(info) helpers, extern helper.
 * Concrete blocker: no known source form keeps a sub-object address computed ahead of a branch; DA1 lists the same
 * open class. Check: fn_check_ltcg <this> ts4_shot_stat_count_88667C98=0x88667C98 --flags /Oc
 * --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32; typedef struct Q5Rel { int off; } Q5Rel;
typedef struct Q5ShotStat { char pad[0x7c]; u32 count_b; u32 count_a; char pad2[0x134 - 0x84]; } Q5ShotStat;
typedef struct Q5ShotInfo { char pad[0x5c]; u32 kind; char pad2[4]; u32 result; char pad3[0x110 - 0x68]; u32 stat_index; } Q5ShotInfo;
typedef struct Q5ShotState { char pad[0x54]; unsigned char active; char pad2[0x80 - 0x55]; Q5ShotInfo info; } Q5ShotState;
typedef struct Q5ShotHost { char pad[0x90]; Q5ShotState state; } Q5ShotHost;
typedef struct Q5StatBank { char pad[0x5c]; Q5Rel stats; } Q5StatBank;
typedef struct Q5ShotTracker { char pad[0x20]; Q5ShotHost *host; char pad2[4]; Q5StatBank *bank; } Q5ShotTracker;
static Q5ShotStat *q5_stat_at(Q5Rel *r, u32 i) { return (Q5ShotStat *)((char *)r + r->off) + i; }
/* Swing_DLL.xex 0x88667C98: when the shot state is active and its result is not 0x7EB30F90, count the shot in its stat
 * record: kind 0xE630E16B bumps +0x80, kind 0x45FFFB93 bumps +0x7c */
/* byte-gap: 41 off (perm best 41); the target keeps the shot info and the stat array head as separate pointers instead of folding the offsets */
void ts4_shot_stat_count_88667C98(Q5ShotTracker *self)
{
    Q5ShotState *st = &self->host->state;
    Q5ShotInfo *info = &st->info;
    u32 idx;
    if (!st->active)
        return;
    idx = info->stat_index;
    if (info->result == 0x7EB30F90)
        return;
    if (info->kind == 0xE630E16B)
        q5_stat_at(&self->bank->stats, idx)->count_a++;
    else if (info->kind == 0x45FFFB93)
        q5_stat_at(&self->bank->stats, idx)->count_b++;
}
