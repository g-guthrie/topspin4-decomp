/* q5f1r_swan: 0x886DC7A8. Per-frame swing-animation refresh: when the scale record is dirty, recompute its four
 * reciprocals (the second one negated), then sync the pose slots at the current rate, clamp the clip weights,
 * drop idle entries and renormalise the candidate shares.
 * Codegen: the pool constants are written as literals (an extern array adds an fmr copy and flips li/lis). */
#include "w4b_types.h"

struct W4bScale {
    float inv[4];                 /* +0x00 */
    W4B_PAD(0x14 - 0x10);
    float w14;
    float w18;
    float w1C;
    float w20;
    W4B_PAD(0x25 - 0x24);
    w4b_u8 dirty;                 /* +0x25 */
};
struct W4bRate { W4B_PAD(0x18); float value; };
struct W4bSelfG {
    W4B_PAD(4);
    struct W4bRate *rate;         /* +0x04 */
    W4B_PAD(0x18 - 0x08);
    struct W4bScale *scale;       /* +0x18 */
};

extern void ts4_pose_slots_sync_886C6590(struct W4bSelfG *self, float x);
extern void ts4_swan_clamp_clip_weights_886CAF98(struct W4bSelfG *self);
extern void ga6_erase_idle_entries_886DC708(struct W4bSelfG *self);
extern void ts4_cand_normalize_shares(struct W4bSelfG *self);

W4B_INLINE struct W4bScale *w4b_scale(struct W4bSelfG *s) { return s->scale; }

void ts4_refresh_scale_886DC7A8(struct W4bSelfG *self)
{
    if (self->scale->dirty) {
        w4b_scale(self)->dirty = 0;
        self->scale->inv[0] = 1.0f / self->scale->w14;
        self->scale->inv[1] = -1.0f / self->scale->w1C;
        self->scale->inv[2] = 1.0f / self->scale->w18;
        self->scale->inv[3] = 1.0f / self->scale->w20;
    }
    ts4_pose_slots_sync_886C6590(self, self->rate->value);
    ts4_swan_clamp_clip_weights_886CAF98(self);
    ga6_erase_idle_entries_886DC708(self);
    ts4_cand_normalize_shares(self);
}
