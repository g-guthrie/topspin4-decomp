/* nearmiss: 10 off (perm best 10, 184 candidates, C++ same); blocker: first-block
 * scheduling only (0x8866A098-A0BC). Target loads self->num_sets (r10) AFTER
 * `add r7,r3,r10` (side*3) and uses r9/r6/r8/r5; ours loads it first into r8.
 * Tried: locals for num_sets-1, helper predicate, per-branch player lookup,
 * index forms, reversed compare, unsigned side - all 10 or worse.
 * Note: private Ev view of Ts4Match+0x4c must become an evidenced match.h field
 * before this can be promoted.
 * Check: tools/fn_check_ltcg.py <this> fn_8866A060=0x8866A060 --flags /Oc
 *   --include ts4_scoring_begin_set_8865C578
 *   --context src/xbox360/q5s_rules_scoring.cpp --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
#include "include/ts4/scoring.h"
typedef struct Ev { char pad[0x1d]; unsigned char set_over; unsigned char match_over; } Ev;
typedef int (*SideFn)(Ts4Scoring *self, unsigned int *who);
static __inline Ev *ev(Ts4Match *m) { return *(Ev **)((char *)m + 0x4c); }
static __inline Ts4ScorePlayer *player(Ts4ScoreState *s, int i) { return (Ts4ScorePlayer *)((char *)s + (i * 0x18 + s->players_rel)); }
static __inline void match_won(Ts4Scoring *self)
{
    self->match->flow->match_over = 1;
    self->match_over = 1;
    ev(self->match)->match_over = 1;
}
static __inline int add_set(Ts4ScorePlayer *p) { p->sets_won++; return p->sets_won; }
void ts4_scoring_begin_set_8865C578(Ts4Scoring *self);
static __inline Ts4ScorePlayer *same(Ts4ScorePlayer *p) { return p; }
static __inline void add1(Ts4ScorePlayer *p) { p->sets_won++; }
static __inline int sets(Ts4ScorePlayer *p) { return p->sets_won; }
void fn_8866A060(Ts4Scoring *self)
{
    int side = (*(SideFn *)((char *)self->vtbl + 0x20))(self, self->match->f_048);
    Ts4ScoreState *s = ts4_rules_score(self->rules);
    Ts4ScorePlayer *p = player(s, side);
    if (self->num_sets - 1 != s->cur_set) {
        same(p)->sets_won++;
        if (same(p)->sets_won * 2 > self->num_sets) { match_won(self); }
        else { s->cur_set++; if (!self->match_over) ts4_scoring_begin_set_8865C578(self); }
    } else { p->sets_won++; match_won(self); }
    self->match->flow->set_over = 1;
    ev(self->match)->set_over = 1;
}
