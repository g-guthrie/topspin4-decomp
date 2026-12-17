/* Swing 886BF260. An enabled controller either shuts down or follows
 * at most eight state transitions before dispatching team movement. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned char Byte;
typedef int Hash;
typedef struct { char pad[0x7c]; unsigned turn; } Flow;
typedef struct { char pad[0x30]; Flow *flow; } Match;
typedef struct { char pad[0x28]; unsigned id; } Team;
typedef struct { char pad[0x48]; Match *match; Team *team; } Player;
typedef struct { Hash *current; void *owner; Hash state; int age; } Plan;
typedef struct {
    char pad[0x1c];
    Player *player;
    char pad20[4];
    void *movement;
    Byte enabled;
    char pad29[3];
    Plan plan;
} Ctrl;

extern Byte fn_886A8170(Ctrl *);
extern int fn_8866BAE0(Ctrl *);
extern Hash fn_886B3CF8(void *, Hash);
extern void ts4_if_call_seq_u32_off1c_88678468(void *, Hash);
extern void fn_886A84C0(void *, Hash);
extern void fn_886B3AE8(Ctrl *, int);
extern void fn_886BD690(void *);

static __forceinline void step(Plan *p)
{
    Hash state = *p->current;
    int i;
    for (i = 0; i < 8; ++i) {
        Hash next = fn_886B3CF8(p->owner, state);
        if (next == state)
            break;
        ts4_if_call_seq_u32_off1c_88678468(p->owner, state);
        state = next;
        fn_886A84C0(p->owner, state);
        p->age = 0;
    }
    *p->current = state;
    p->state = state;
    ++p->age;
}

void fn_886BF260(Ctrl *c)
{
    if (c->enabled) {
        Byte stop = fn_886A8170(c);
        int selected = fn_8866BAE0(c);
        if (stop || (Byte)selected) {
            fn_886B3AE8(c, selected);
            c->enabled = 0;
        } else {
            step(&c->plan);
        }
        if (c->player->match->flow->turn == c->player->team->id)
            fn_886BD690(c->movement);
    }
}
