/* Swing_DLL.xex 0x888D0F00: assign three cue ids to free cues.
 * On first use fills the static id table lbl_88D4BD84 (guard bit 0 of lbl_88D4BD90) with 0x1FA594C8, 0x873CB0F8 and
 * 0xFACE0FFC. Then for each id it takes the next cue of the player's self-relative cue table (0x170-byte entries) whose
 * state is 0, marks it with 0x5EC616BF, stores the id, the channel and time 0, and records param at player +0xc4.
 * The cursor carries over between ids, so each id goes to a different cue; ids left over when the table runs out are
 * dropped.
 * LTCG route, /Oc. The id is copied with memcpy (lever D): a plain `e->id = *ids` puts the id store after the
 * channel and time stores (2 off). */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef struct Q5sCueAsg_Cue {
    u8 pad[0x44];
    u32 state;    /* 0x44 */
    int time;     /* 0x48 */
    u32 id;       /* 0x4c */
    u8 pad50;
    u8 channel;   /* 0x51 */
    u8 pad52[0x170 - 0x52];
} Q5sCueAsg_Cue;

typedef struct Q5sCueAsg_Tab { int first; int count; } Q5sCueAsg_Tab;

typedef struct Q5sCueAsg_Player {
    u8 pad[0x7c];
    Q5sCueAsg_Tab *cues;  /* 0x7c */
    u8 pad80[0xc4 - 0x80];
    int last_param;       /* 0xc4 */
} Q5sCueAsg_Player;

extern u32 lbl_88D4BD90;     /* lazy-init guard */
extern u32 lbl_88D4BD84[3];  /* cue ids */

static __inline Q5sCueAsg_Cue *q5s_cue_asg_begin(Q5sCueAsg_Tab *t)
{
    Q5sCueAsg_Cue *e = 0;
    if (t->first != -1) e = (Q5sCueAsg_Cue *)((char *)t + t->first);
    return e;
}

static __inline Q5sCueAsg_Cue *q5s_cue_asg_end(Q5sCueAsg_Tab *t)
{
    Q5sCueAsg_Cue *e = 0;
    if (t->first != -1) e = (Q5sCueAsg_Cue *)((char *)t + t->first + t->count * sizeof(Q5sCueAsg_Cue));
    return e;
}

/* 0x888D0F00 */
void ts4_cue_assign_free_888D0F00(Q5sCueAsg_Player *pl, u8 channel, int param)
{
    u32 *ids = lbl_88D4BD84;
    u32 g = lbl_88D4BD90;
    Q5sCueAsg_Cue *e, *end;
    int k;
    if (!(g & 1)) {
        lbl_88D4BD90 = g | 1;
        ids[0] = 0x1FA594C8;
        ids[1] = 0x873CB0F8;
        ids[2] = 0xFACE0FFC;
    }
    e = q5s_cue_asg_begin(pl->cues);
    end = q5s_cue_asg_end(pl->cues);
    for (k = 0; k < 3; k++, ids++) {
        for (; e != end; e++) {
            if (!e->state) {
                e->state = 0x5EC616BF;
                memcpy(&e->id, ids, 4);
                e->channel = channel;
                e->time = 0;
                pl->last_param = param;
                break;
            }
        }
    }
}
