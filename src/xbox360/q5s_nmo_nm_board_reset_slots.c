/*
 * q5s nmo: board reset slots (Swing_DLL.xex 0x8868FAB8, /Oc).
 * Resets the four player slots of the board's self-relative slot array (+0x70) and the ball slot (+0x120):
 * position <- lbl_880FC650, id/used/tail cleared, track reset via fn_88272340; clears each player's
 * ready flag (+0x93).
 * Operand order: the track-address site reads the slot array's offset through an address-taken local
 * (offset-second add), the tail site uses the (offset + k*0xe0) form, and the players lookup uses an
 * explicit byte-offset counter (base-first lwzx).
 */
#include "vx1_vector.h"
extern const __vector4 lbl_880FC650;
void fn_88272340(void *track);

typedef struct Q5sNmoBrd_Tail { int a, b, c; unsigned char flag; char p[3]; } Q5sNmoBrd_Tail;
typedef struct Q5sNmoBrd_Slot {
    __vector4 pos;
    int id;
    unsigned char used;
    char p0[0xb];
    char track[0xb0];
    Q5sNmoBrd_Tail tail;
} Q5sNmoBrd_Slot; /* 0xE0 */
typedef struct Q5sNmoBrd_RelSlots { int offset; } Q5sNmoBrd_RelSlots; /* self-relative Slot[4] */
typedef struct Q5sNmoBrd_Board { char p[0x70]; Q5sNmoBrd_RelSlots slots; char q[0xac]; Q5sNmoBrd_Slot ball; } Q5sNmoBrd_Board;
typedef struct Q5sNmoBrd_Player { char p[0x93]; unsigned char ready; } Q5sNmoBrd_Player;
typedef struct Q5sNmoBrd_Match { void *vt; Q5sNmoBrd_Player **players; char p[0x28]; Q5sNmoBrd_Board *board; } Q5sNmoBrd_Match;

static __inline void q5s_nmo_brd_tail_clear(Q5sNmoBrd_Tail *t) { t->a = 0; t->b = 0; t->c = 0; t->flag = 0; }
static __inline Q5sNmoBrd_Slot *q5s_nmo_brd_base(Q5sNmoBrd_RelSlots *r)
{
    return (Q5sNmoBrd_Slot *)((char *)r + r->offset);
}
static __inline Q5sNmoBrd_Slot *q5s_nmo_brd_base_v(Q5sNmoBrd_RelSlots *r)
{
    int off;
    int *po = &off;
    *po = r->offset;
    return (Q5sNmoBrd_Slot *)((char *)r + off);
}
static __inline Q5sNmoBrd_Slot *q5s_nmo_brd_at(Q5sNmoBrd_RelSlots *r, int off)
{
    return (Q5sNmoBrd_Slot *)((char *)r + (r->offset + off));
}

void ts4_board_reset_slots_8868FAB8(Q5sNmoBrd_Match *m)
{
    int k;
    int o4;
    __vector4 init = lbl_880FC650;
    Q5sNmoBrd_Slot *s;
    for (k = 0, o4 = 0; k < 4; k++, o4 += 4) {
        Q5sNmoBrd_Player **pp;
        s = &q5s_nmo_brd_base(&m->board->slots)[k];
        s->pos = init;
        s->id = 0;
        s->used = 0;
        fn_88272340(q5s_nmo_brd_base_v(&m->board->slots)[k].track);
        q5s_nmo_brd_tail_clear(&q5s_nmo_brd_at(&m->board->slots, k * 0xe0)->tail);
        pp = (Q5sNmoBrd_Player **)((char *)m->players + o4);
        if (*pp)
            (*(Q5sNmoBrd_Player **)((char *)m->players + o4))->ready = 0;
    }
    init = lbl_880FC650;
    s = &m->board->ball;
    s->id = 0;
    s->pos = init;
    s->used = 0;
    fn_88272340(m->board->ball.track);
    q5s_nmo_brd_tail_clear(&m->board->ball.tail);
}
