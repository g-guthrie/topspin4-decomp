/* World pad rumble update (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned char u8;

typedef struct Q5sWorldRumble_Osc {
    int count;
    float v;
    float step;
    float hi;
    float lo;
    unsigned hiMode;
    unsigned loMode;
} Q5sWorldRumble_Osc;
typedef struct Q5sWorldRumble_Slot {
    Q5sWorldRumble_Osc osc[2];  /* +0x00, +0x1c */
    u8 active;                  /* +0x38 */
} Q5sWorldRumble_Slot;
typedef struct Q5sWorldRumble_Self {
    u8 pad00[0x1c];
    Q5sWorldRumble_Slot slots[8];   /* +0x1c */
    u8 paused;                      /* +0x1fc */
} Q5sWorldRumble_Self;

extern const float g_ts4_event_value;
u8 ts4_pad_send_stick_888C5C00(Q5sWorldRumble_Self *o, int pad, float x, float y);
void ts4_oscillator_step_888C24B0(Q5sWorldRumble_Osc *o);
void ts4_world_rumble_update_888C5C90(Q5sWorldRumble_Self *self);

/* 0x888C5C90: per pad, send the two motor levels and step the running oscillators; a pad whose
 * two oscillators have both finished gets one zero send and is then marked idle (-1) */
void ts4_world_rumble_update_888C5C90(Q5sWorldRumble_Self *self)
{
    unsigned i;
    float zero;
    if (self->paused)
        return;
    zero = g_ts4_event_value;
    for (i = 0; i < 8; i++) {
        Q5sWorldRumble_Slot *s = &self->slots[i];
        if (!s->active)
            continue;
        if (s->osc[0].count == 0 && s->osc[1].count == 0) {
            if (ts4_pad_send_stick_888C5C00(self, i, zero, zero)) {
                s->osc[0].count = -1;
                s->osc[1].count = -1;
            }
        } else if (s->osc[0].count > 0 || s->osc[1].count > 0) {
            int j;
            ts4_pad_send_stick_888C5C00(self, i, s->osc[0].v, s->osc[1].v);
            for (j = 0; j < 2; j++) {
                if (s->osc[j].count > 0)
                    ts4_oscillator_step_888C24B0(&s->osc[j]);
            }
        }
    }
}
