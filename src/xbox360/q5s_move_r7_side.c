/*
 * Top Spin 4 (Swing_DLL.xex): movement helpers (q5s round 7, subsystem move).
 * Byte-exact on the plain route (tools/fn_check.py, base flags).
 */
#include "include/ts4/ts4.h"

/* Object at Ts4Player+0x28: only the type hash at +0x0C is read here. */
typedef struct Ts4MoveSideKind {
    char pad_0000[0xC];
    unsigned int type_hash;                      /* +0x0C compared with 0xDA554856 */
} Ts4MoveSideKind;

/* Component whose player link sits at +0x18 (class not identified). */
typedef struct Ts4MoveSideOwner {
    char pad_0000[0x18];
    struct Ts4Player *player;                    /* +0x18 */
} Ts4MoveSideOwner;

static __inline unsigned char ts4_move_side_gt(float a, float b) { return a > b; }
static __inline unsigned char ts4_move_side_lt(float a, float b) { return a < b; }

/*
 * 0x88660D10: is `hash` one of the two animation hashes allowed for the player's side of the court?
 * The side comes from the local z against +/- the central corridor half width; the player kind 0xDA554856
 * swaps the two side-specific hashes. Inside the corridor the two side hashes are allowed.
 */
void ts4_move_side_hash_allowed_88660D10(Ts4MoveSideOwner *self, unsigned int hash, unsigned char *out)
{
    float t = self->player->tuning->central_corridor_z;
    __vector4 v = self->player->state->local_position.v;
    if (ts4_move_side_gt(v.v[2], t)) {
        if (((Ts4MoveSideKind *)(unsigned long)self->player->f_028)->type_hash == 0xda554856)
            *out = hash == 0x3f3a4df2 || hash == 0x5fa393b7;
        else
            *out = hash == 0x3f3a4df2 || hash == 0x1db77bad;
    } else {
        __vector4 w = self->player->state->local_position.v;
        if (ts4_move_side_lt(w.v[2], -t)) {
            if (((Ts4MoveSideKind *)(unsigned long)self->player->f_028)->type_hash == 0xda554856)
                *out = hash == 0x3f3a4df2 || hash == 0x1db77bad;
            else
                *out = hash == 0x3f3a4df2 || hash == 0x5fa393b7;
        } else
            *out = hash == 0x5fa393b7 || hash == 0x1db77bad;
    }
}
