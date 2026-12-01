/* Swing animation engine: playback rate of the swing layer. */

typedef struct Q5sR8RateKey { unsigned int key; float time; } Q5sR8RateKey;
typedef struct Q5sR8RateDesc { char pad_00[0x64]; char table[1]; /* +0x64 */ } Q5sR8RateDesc;
typedef struct Q5sR8RateClip { char pad_00[8]; Q5sR8RateDesc *desc; /* +0x08 */ } Q5sR8RateClip;
typedef struct Q5sR8RateLayer { char pad_00[4]; Q5sR8RateClip *clip; /* +0x04 */ } Q5sR8RateLayer;
typedef struct Q5sR8RateState {
    unsigned char active;            /* +0x00 */
    char pad_01[3];
    unsigned int key;                /* +0x04 */
    char pad_08[0x48 - 0x08];
    float rate;                      /* +0x48 */
    char pad_4c[4];
    unsigned int frame;              /* +0x50 */
    char pad_54[1];
    unsigned char on;                /* +0x55 */
    char pad_56[0x5B - 0x56];
    unsigned char use_rate;          /* +0x5B */
    char pad_5c[0x5F - 0x5C];
    unsigned char hold;              /* +0x5F */
    char pad_60[0x408 - 0x60];
    float pending_rate;              /* +0x408 */
    unsigned char pending;           /* +0x40C */
} Q5sR8RateState;
typedef struct Q5sR8RateFlags { char pad_00[0x12]; unsigned char keep; /* +0x12 */ } Q5sR8RateFlags;
typedef struct Q5sR8RateCfg { char pad_00[0x48]; Q5sR8RateFlags *flags; /* +0x48 */ } Q5sR8RateCfg;
typedef struct Q5sR8RateCtx {
    char pad_00[0x10];
    Q5sR8RateCfg *cfg;               /* +0x10 */
    Q5sR8RateState *state;           /* +0x14 */
    char pad_18[0x5F4 - 0x18];
    unsigned char *enabled;          /* +0x5F4 */
} Q5sR8RateCtx;
typedef struct Q5sR8RateOwner {
    char pad_00[0x14];
    float rate;                      /* +0x14 */
    float frame;                     /* +0x18 */
    char pad_1c[4];
    Q5sR8RateCtx *ctx;               /* +0x20 */
    char pad_24[0x5C - 0x24];
    Q5sR8RateLayer **layers;         /* +0x5C */
    char pad_60[0xA0 - 0x60];
    char timer[4];                   /* +0xA0 */
    unsigned char timer_on;          /* +0xA4 */
} Q5sR8RateOwner;

static const float q5s_r8_rate_zero = 0.0f;

void ts4_if_get_u32_offc_886C7060(void *timer);
Q5sR8RateKey *ts4_find_record_by_key_88265440(void *table, const unsigned int *key);
float ts4_layer_time_warp_886D1408(Q5sR8RateLayer *l, float t);

/* 0x886D62F8: take a pending rate from the state (or tick the timer), then pick the rate: the owner's
 * when kept, else 1; the state's own rate when set; 0 while holding a frame (remembering the frame);
 * 0 when the layer's warped key time lands on that frame. */
float ts4_swing_rate_886D62F8(Q5sR8RateOwner *self)
{
    Q5sR8RateCtx *ctx = self->ctx;
    Q5sR8RateState *st;
    float rate;
    float zero;
    if (*ctx->enabled) {
        if (ctx->state->pending) {
            self->rate = ctx->state->pending_rate;
            self->ctx->state->pending = 0;
        } else if (self->timer_on) {
            ts4_if_get_u32_offc_886C7060(self->timer);
        }
    }
    ctx = self->ctx;
    if (ctx->cfg->flags->keep)
        rate = self->rate;
    else
        rate = 1.0f;
    st = ctx->state;
    if (st->on) {
        if (st->use_rate)
            rate = st->rate;
        zero = q5s_r8_rate_zero;
        if (st->hold) {
            rate = zero;
            self->frame = (float)st->frame;
        }
        st = ctx->state;
        if (st->active) {
            Q5sR8RateLayer *l = self->layers[0];
            Q5sR8RateKey *k = ts4_find_record_by_key_88265440(l->clip->desc->table, &st->key);
            if (k != 0 && (int)ts4_layer_time_warp_886D1408(l, k->time) - (int)self->frame == 0)
                return zero;
        }
    }
    return rate;
}
