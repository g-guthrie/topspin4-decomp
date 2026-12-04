/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): end-of-match body animation choice for a player.
 * The player's body animation set starts at the lose state (0x87B1920F); a player on the winning team
 * gets the win state (0x4A4FA42E) when the judge accepts the win (or, without a judge, the gameplay
 * interface's +0xD6 flag says so), and also when its score + 1 differs from the other side's and +0x74 is set.
 *
 * Codegen notes (LTCG route, /Oc):
 * - The win hash stays in r28 across the judge call only with the nested if/else-if form (one store per arm,
 *   tail-merged); a ternary or a bool local merges the compares and rematerializes the constant late.
 * - The f_074 test re-reads match->hud only when each hud read goes through the inline accessor.
 * - `add r9,r9,r10` / `cmpw (w+1), other` need the other side's points read into a local first.
 */
#include "include/ts4/ts4.h"
#include "include/ts4/scoring.h"

/* Judge object at owner +0x08: only vtable slot 9 is called here. */
class Q5sR7WinJudge {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual unsigned char accepts(int team, unsigned int key); /* +0x24 */
};

/* The caller's object: match pointer at +0x04 (as Q5aMatchOwner of 0x88669B98) and the judge at +0x08. */
struct Q5sR7AnimOwner {
    void *f_00;
    struct Ts4Match *match;  /* +0x04 */
    Q5sR7WinJudge *judge;    /* +0x08 */
};

static inline Ts4GameplayInterface *q5s_r7_hud(Q5sR7AnimOwner *o) { return o->match->hud; }

static inline Ts4ScorePlayer *q5s_r7_score_at(int *rel, int i)
{
    return (Ts4ScorePlayer *)((char *)rel + *rel) + i;
}

/* Swing_DLL.xex 0x88669A98 */
extern "C" void ts4_player_set_end_body_anim_88669A98(Q5sR7AnimOwner *self, struct Ts4Player *player)
{
    player->state->anim_body = 0x87B1920Fu;
    {
        struct Ts4Match *m = self->match;
        int w = m->flow->winner_team;
        if (player->team->team == w) {
            struct Ts4GameplayInterface *hud = m->hud;
            unsigned int code = 0x4A4FA42Eu;
            if (hud->f_0e4) {
                if (self->judge->accepts(w, *m->f_048))
                    player->state->anim_body = code;
            } else if (hud->f_0d6) {
                player->state->anim_body = code;
            }
            {
                int other = q5s_r7_score_at(&q5s_r7_hud(self)->self_off, 1 - w)->points;
                if (q5s_r7_score_at(&q5s_r7_hud(self)->self_off, w)->points + 1 != other && q5s_r7_hud(self)->f_074)
                    player->state->anim_body = code;
            }
        }
    }
}
