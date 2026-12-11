/* nmo 2026-12-02: still 1 off (merge add r31,r4). Also tried: address-taken sum/i/s locals (size changes), an address-taken or block-local per-iteration x (4-5 off), declaration-order permutations, sum init in for/before for, `sum = sum + a + b`, two `sum +=` statements, while loop, the LTCG route (same 1 off), and pad grids (padgrid 0-16 after `int i;`; 9x9 unused pads after s/sum: 15 combos at 1 off, none 0). */
/* nearmiss: 1 off (q5s 2026-11-24); concrete blocker: the unrolled-by-2 loop merges its accumulators as `add r11,r4,r31` in the target, ours `r31,r4`. Also tried: unsigned/long sum, split sums, sum = x + sum, i < cur+1, and C++ self-relative RelArray/RelPtr members (`?Total@Obj@@QAAHXZ`: 8 off, the remainder loop changes and the merge stays r31,r4); perm_auto --targeted 900 s found nothing (baseline 1). */
/* NEAR MISS (1 off: the compiler-unrolled loop merges its two accumulators as r31 + r4 instead
 * of r4 + r31). Tried statement orders, helpers, while/for, long sum.
 * 0x88669F30: total of both sides' per-game values over games 0..current
 * (inclusive), from the two self-relative 12-byte tables of the score block. */
typedef struct Game { int value; int p[2]; } Game;
typedef struct Rel { int offset; } Rel;
typedef struct Block { Rel a; char p[0x18 - 4]; Rel b; } Block;
typedef struct BRel { int offset; } BRel;
typedef struct Score { char p[0x24]; BRel block; char p2[0x30 - 0x28]; int current; } Score;
typedef struct Obj { char p[8]; Score *score; } Obj;
static __inline Block *blk(BRel *r) { return (Block *)((char *)r + r->offset); }
static __inline Game *at(Rel *t, int i) { return (Game *)((char *)t + (i * sizeof(Game) + t->offset)); }
static __inline int gv(Rel *t, int i) { return at(t, i)->value; }
int ts4_total_game_values_88669F30(Obj *o)
{
    Score *s = o->score;
    int sum = 0;
    int i;
    for (i = 0; i <= s->current; i++)
        sum += gv(&blk(&s->block)->a, i) + gv(&blk(&s->block)->b, i);
    return sum;
}
