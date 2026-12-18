/* Swing 88676898. Preserve the existing point target when StartSet
 * already selected a super tie-break. Separate stores in the ordinary
 * branch reproduce the early load of the score destination. */
#include "rt1_scoring.h"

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
        s->tiebreak = 0;
        if (self->owner->config->format == RT1_FORMAT_SHORT)
            self->owner->b44->point_target = 1;
        else
            self->owner->b44->point_target = 4;
    }
    ts4_reset_shot_records_88674D58(*(void **)((char *)self->owner + 0x4c));
}
