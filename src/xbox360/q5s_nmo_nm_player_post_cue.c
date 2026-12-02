/*
 * q5s nmo: player post role cue (Swing_DLL.xex 0x886A5C88, /Oc).
 * Posts the player's role cue for the current rally slot: 0x13F624D9 (mode 0) when the player both owns
 * the slot entry and is the side to act, 0x40CF36C5 (mode 8) when only one of the two holds,
 * 0x20485EC3 (mode 8) otherwise.
 * Register numbering: reading the slot table's self-relative offset through an address-taken local
 * gives the target's r8 = slot*8 / r9 = offset pair (a direct t->offset read swaps them).
 */
typedef struct Q5sNmoCue_Id { unsigned int value; } Q5sNmoCue_Id;
typedef struct Q5sNmoCue_SlotEntry { int owner; int pad; } Q5sNmoCue_SlotEntry;
typedef struct Q5sNmoCue_SlotTable { int offset; int count; } Q5sNmoCue_SlotTable;
typedef struct Q5sNmoCue_Rally {
    char p[0x48];
    Q5sNmoCue_SlotTable slots;
    char p2[0x54 - 0x50];
    int acting;
} Q5sNmoCue_Rally;
typedef struct Q5sNmoCue_Match { char p[0x44]; Q5sNmoCue_Rally *rally; } Q5sNmoCue_Match;
typedef struct Q5sNmoCue_Turn { char p[0x28]; int slot; } Q5sNmoCue_Turn;
typedef struct Q5sNmoCue_Cues Q5sNmoCue_Cues;
typedef struct Q5sNmoCue_Player {
    char p[0x18];
    int id;
    char p2[0x48 - 0x1c];
    Q5sNmoCue_Match *match;
    Q5sNmoCue_Turn *turn;
    char p3[0x60 - 0x50];
    Q5sNmoCue_Cues *cues;
} Q5sNmoCue_Player;

void ts4_play_cue_variant_886D7430(Q5sNmoCue_Cues *c, Q5sNmoCue_Id *cue, int mode, void *arg);

static __inline int q5s_nmo_cue_offset(Q5sNmoCue_SlotTable *t)
{
    int o;
    int *po = &o;
    *po = t->offset;
    return o;
}

void ts4_player_post_role_cue_886A5C88(Q5sNmoCue_Player *pl, void *arg)
{
    Q5sNmoCue_Rally *r = pl->match->rally;
    int slot = pl->turn->slot;
    Q5sNmoCue_SlotTable *t = &r->slots;
    unsigned char owns = ((Q5sNmoCue_SlotEntry *)((char *)t + q5s_nmo_cue_offset(t)))[slot].owner == pl->id;
    Q5sNmoCue_Id cue;
    int mode;
    if (r->acting == slot) {
        if (owns) { cue.value = 0x13F624D9; mode = 0; }
        else { cue.value = 0x40CF36C5; mode = 8; }
    } else {
        if (owns) { cue.value = 0x40CF36C5; mode = 8; }
        else { cue.value = 0x20485EC3; mode = 8; }
    }
    ts4_play_cue_variant_886D7430(pl->cues, &cue, mode, arg);
}
