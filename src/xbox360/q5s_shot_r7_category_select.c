/* Q5S r7 shot: SwingCategory_Select (Swing_DLL.xex 0x886B0250, LTCG MATCH /Oc; retires the equivalent
 * rt1_eq_swing_category_select.c). No swing at the end of a point (mode 2 with this player's record unclassified),
 * in match-flow state 0x85E3E155 or with state +0xFBC set; otherwise walk the Normal (+0x4D8), AutoSwingGood
 * (+0x520) or AutoSwingBad (+0x568) class lists of the tuning.
 * Codegen notes: the point-over test is an inline helper that re-reads self->player->match (the target reloads
 * match +0x48 for the flow test); the class-list walker is called with autoswing as a third argument (the
 * target sets r5 = autoswing at entry; the matched callee 0x886B01A8 ignores it). */
#include "include/ts4/ts4.h"
extern const float lbl_8814B910;              /* 0.5f */
typedef struct Q5sR7Record { char pad_00[0x84]; unsigned int outcome; } Q5sR7Record;
typedef struct Q5sR7MatchPlayer { char pad_00[0x88]; Q5sR7Record *record; } Q5sR7MatchPlayer;

typedef unsigned char (*Q5sR7ByClass)(Ts4SwingController *, void *, unsigned char);
#ifdef _MSC_VER
#define Q5S_R7_BY_CLASS ((Q5sR7ByClass)ts4_swing_category_by_class_886B01A8)
#else /* host syntax checks: the third argument only exists in the target's register use */
#define Q5S_R7_BY_CLASS(s, l, a) ((void)(a), ts4_swing_category_by_class_886B01A8((s), (l)))
#endif
static __inline int q5s_r7_point_over(Ts4SwingController *self)
{
    Ts4Player *p = self->player;
    if (*(int *)p->match->mode == 2
        && ((Q5sR7MatchPlayer **)p->match->players)[p->team->state->f_048]->record->outcome == 0x280AE84Du)
        return 1;
    return 0;
}

unsigned char ts4_swing_mode_category_select_886B0250(Ts4SwingController *self, unsigned char autoswing)
{
    Ts4Player *p = self->player;
    unsigned char result = 0;
    if (!q5s_r7_point_over(self) && p->match->flow->state != 0x85E3E155u && !p->state->flag_fbc) {
        Ts4PlayerState *s = p->state;
        if (autoswing) {
            float margin = lbl_8814B910 - s->slow_down;
            if (s->autoswing_good || (unsigned char)(*(unsigned short *)&margin >> 15))
                result = Q5S_R7_BY_CLASS(self, p->tuning->category_lists + 0x48, autoswing);
            else
                result = Q5S_R7_BY_CLASS(self, p->tuning->category_lists + 0x90, autoswing);
        } else {
            result = Q5S_R7_BY_CLASS(self, p->tuning->category_lists, autoswing);
        }
    }
    return result;
}
