/* nearmiss: 81 off, same size (perm best 70 on an earlier shape); regalloc only in the first half, then the
 * target loads owner->config->format BEFORE testing lead2/cap (same block as the lead2 test) and has no
 * clrlwi after the adde of lead2 (an inline ge() helper removes it: 80 off, size -4). Needed so far: the b44
 * pointer as a local AND a separate score local; players reached through &b->rules.score. */
/* Swing_DLL.xex 0x88669CF8 (rules): StdScoring_PointWinsMatch (scoring vtable +0x24).
 * Would a point won by `player` end the match: the point must count (in the serve phase only a
 * judged, non-let point does), win the game (target reached with a two-point lead, the 99-point
 * tie-break cap or the short format), win the set (tie-break, or enough games with a two-game
 * lead) and then the match (last possible set, or a majority of the sets). Plain route. */
#include "../rt1_scoring.h"

struct Ts4FlowJudge { ts4_u8 pad_00[0xA8]; int judged_side; /* +0xA8 */ };

static struct Rt1ScorePlayer *ts4_score_player(struct Rt1ScoreState *s, int i)
{
    return (struct Rt1ScorePlayer *)((char *)s + (s->players_rel + i * 24));
}
static struct Rt1SetEntry *ts4_set_entry(struct Rt1ScorePlayer *p, int i)
{
    return (struct Rt1SetEntry *)((char *)p + (p->sets.offset + i * 12));
}
static ts4_bool ts4_side_is_judged(struct Rt1Scoring *self, int player)
{
    if (player == -1 || player == ((struct Ts4FlowJudge *)self->owner->flow)->judged_side
        || self->owner->flow->judging_disabled)
        return 0;
    return 1;
}

/* Swing_DLL.xex 0x88669CF8 */
extern "C" ts4_bool ts4_std_scoring_point_wins_match_88669CF8(struct Rt1Scoring *self, int player)
{
    struct Rt1ScoreB44Rules *b = (struct Rt1ScoreB44Rules *)self->owner->b44;
    struct Rt1ScoreState *score = &b->rules.score;
    struct Rt1ScorePlayer *me = ts4_score_player(&b->rules.score, player);
    struct Rt1ScorePlayer *op = ts4_score_player(&b->rules.score, 1 - player);
    ts4_bool result = 0;
    ts4_bool counts = 1;

    if (self->owner->flow->serve_phase) {
        if (ts4_side_is_judged(self, player)) {
            if (!((struct Rt1ScoreB44Rules *)self->owner->b44)->rules.pad_0a)
                counts = 0;
        } else {
            if (RT1_REASON_LET == self->owner->info->reason)
                counts = 0;
        }
    }
    if (counts) {
        int pts = me->points + 1;
        if (pts >= self->owner->b44->point_target) {
            ts4_bool lead2 = pts - op->points >= 2;
            ts4_bool cap = score->tiebreak && pts == 99;
            ts4_u32 format = self->owner->config->format;
            if (lead2 || cap || format == RT1_FORMAT_SHORT) {
                ts4_bool set_won = 0;
                int games = ts4_set_entry(me, score->cur_set)->games + 1;
                if (score->tiebreak
                    || (games >= self->games_to_win && games - ts4_set_entry(op, score->cur_set)->games >= 2))
                    set_won = 1;
                if (set_won) {
                    if (self->num_sets - 1 == score->cur_set || (me->sets_won + 1) * 2 > self->num_sets)
                        result = 1;
                }
            }
        }
    }
    return result;
}
