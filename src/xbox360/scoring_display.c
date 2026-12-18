/* Swing 8865C648. The scoreboard publishes player zero before loading
 * player one's count, then reloads player zero for the first-deuce test. */
#include "rt1_scoring.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

static __forceinline int display_points(ts4_bool tie, int points)
{
    if (!tie && points) {
        switch (points) {
        case 1: points = 15; break;
        case 2: points = 30; break;
        case 3: points = 40; break;
        }
    }
    return points;
}

void fn_8865C648(struct Rt1Scoring *self)
{
    struct Rt1ScoreState *s = &self->rules->score;
    struct Rt1ScorePlayer *p = (struct Rt1ScorePlayer *)((char *)s + s->players_rel);
    volatile struct Rt1ScorePlayer *board = p;
    int second;
    ts4_bool tie;
    ts4_bool *flag = &tie;
    s->deuce = 0;
    s->first_deuce = 0;
    if (!s->tiebreak && (p[0].points > 3 || p[1].points > 3)) {
        if (p[0].points == p[1].points) {
            p[0].display = 40;
            p[1].display = 40;
            s->deuce = 1;
        } else if (p[0].points > p[1].points) {
            p[0].display = -1;
            p[1].display = 40;
        } else {
            p[0].display = 40;
            p[1].display = -1;
        }
        return;
    }
    board[0].display = display_points(s->tiebreak, p[0].points);
    second = board[1].points;
    *flag = s->tiebreak;
    board[1].display = display_points(tie, second);
    if (board[0].points == 3 && second == 3) {
        s->deuce = 1;
        s->first_deuce = 1;
    }
}
