/* Q5S r7 shot: out-of-play test for the hitting player (Swing_DLL.xex 0x8866B5B8, LTCG MATCH /Oc).
 * Codegen notes: the side-flipped body position comes from an inline helper that re-reads self->player
 * (the target reloads +0x1C after the reach compare); `if (a < b) behind = 1; else behind = 0;` keeps the
 * flag in r10 unextended until its test; the result is a `? 1 : 0` select (li 0 / li 1 + clrlwi). */
#include "include/ts4/ts4.h"
#include "vx1_vector.h"

typedef struct Q5sR7ShotLimits { char pad_000[0x2C8]; float reach; /* +0x2C8 */ } Q5sR7ShotLimits;
typedef struct Q5sR7OutOfPlay {
    char pad_00[0x1C];
    Ts4Player *player;          /* +0x1C */
    Q5sR7ShotLimits *limits;    /* +0x20 */
} Q5sR7OutOfPlay;

/* Body position (match +0x5C -> +0x24 -> +0x5E0), mirrored in x and z on the far side. */
static __inline void q5s_r7_side_pos(Q5sR7OutOfPlay *c, Vx1Vec *pos)
{
    char *body = *(char **)(*(char **)((char *)c->player->match + 0x5C) + 0x24);
    pos->v = ((Vx1Vec *)(body + 0x5E0))->v;
    if (c->player->state->f_8d0 == (int)0xA2EDA1E7) {
        vx1_vec_set_x(pos, -vx1_vec_x(pos));
        vx1_vec_set_z(pos, -vx1_vec_z(pos));
    }
}

unsigned char ts4_shot_out_of_play_8866B5B8(Q5sR7OutOfPlay *c)
{
    Ts4Player *p = c->player;
    unsigned char behind;
    Vx1Vec pos;
    Ts4PlayerState *s;
    float d;
    if (p->tuning->f_5c0 < c->limits->reach) behind = 1; else behind = 0;
    q5s_r7_side_pos(c, &pos);
    s = p->state;
    {
        Vx1Vec a;
        a.v = ((Vx1Vec *)&s->local_position)->v;
        d = vx1_vec_x(&a) - vx1_vec_x(&pos);
    }
    return ((unsigned char)(*(unsigned short *)&d >> 15) || behind || s->is_smash || s->is_volley
            || s->f_5dd || s->f_5de || s->f_5df) ? 1 : 0;
}
