/* Swing 88676898. Five scheduling differences at +0x94 with /Oc.
 * The target loads the score destination before comparing the format. */
#include "../rt1_scoring.h"

extern void ts4_reset_shot_records_88674D58(void *stats);

static __inline struct Rt1SetEntry *entry(struct Rt1ScorePlayer *p, int i)
{
    return (struct Rt1SetEntry *)((char *)p + (p->sets.offset + 12*i));
}

static __inline struct Rt1ScorePlayer *players(struct Rt1ScoreState *s)
{
    return (struct Rt1ScorePlayer *)((char *)s + s->players_rel);
}

void fn_88676898(struct Rt1Scoring *self)
{
    struct Rt1ScoreState *s = &self->rules->score;
    struct Rt1ScorePlayer *p = players(s);
    struct Rt1ScorePlayer *q = players(s) + 1;
    int i = s->cur_set;
    int n = self->games_to_win;
    if (entry(p, i)->games == n && entry(q, i)->games == n) {
        if (!s->tiebreak) {
            s->tiebreak = 1;
            self->owner->b44->point_target = 7;
        }
    } else {
        int target = 1;
        s->tiebreak = 0;
        if (self->owner->config->format != RT1_FORMAT_SHORT)
            target = 4;
        self->owner->b44->point_target = target;
    }
    ts4_reset_shot_records_88674D58(*(void **)((char *)self->owner + 0x4c));
}
