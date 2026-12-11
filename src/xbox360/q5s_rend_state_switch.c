/* Renderer state objects: per-state dispatch stubs (Pam Display renderer). Plain route, /Oc. */

/* Object with an "active" byte at +0xC (read by ts4_if_get_u8_offc_886ED280) and a state index at +0x28. */
typedef struct Ts4RendStateObj {
    char pad_0000[0xC];
    unsigned char mode;     /* +0x0C V 886ED218: compared with 1 */
    char pad_000D[0x1B];
    int state;              /* +0x28 V 886ED218: 0..9 dispatch index */
} Ts4RendStateObj;

/* 0x886ED218 (no caller in the image): when the object is in mode 1 and its state is below 10, dispatches
 * on the state through a 10-entry jump table whose cases are all empty in the retail build. Every path
 * returns the object: that is what keeps the ten case blocks apart until after register allocation, so the
 * jump table survives although nothing is left in the cases. */
#define TS4_REND_STATE_CASE(n) case n: return self;
Ts4RendStateObj *ts4_rend_state_dispatch_empty_886ED218(Ts4RendStateObj *self)
{
    if (self->mode == 1 && self->state < 10) {
        switch (self->state) {
        TS4_REND_STATE_CASE(0) TS4_REND_STATE_CASE(1) TS4_REND_STATE_CASE(2) TS4_REND_STATE_CASE(3)
        TS4_REND_STATE_CASE(4) TS4_REND_STATE_CASE(5) TS4_REND_STATE_CASE(6) TS4_REND_STATE_CASE(7)
        TS4_REND_STATE_CASE(8) TS4_REND_STATE_CASE(9)
        }
    }
    return self;
}
