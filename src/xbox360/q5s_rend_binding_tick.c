/* Renderer: per-frame countdown of a data-handle binding. LTCG route, /Oc. */
typedef unsigned char u8;

/* Handle binding (C view of the class in q5s_rend_handle_ready.cpp; same layout). */
typedef struct Ts4RendHandleBinding {
    void *source;           /* +0x00 V 886EF330: handle source (virtual) */
    int pending_4;          /* +0x04 V 886F31F8: 0 = nothing pending */
    int countdown_8;        /* +0x08 V 886F31F8: frames left */
    u8 enabled_c;           /* +0x0C V 886EF3B8 886F31F8 */
    u8 enabled_d;           /* +0x0D V 886EF330 */
} Ts4RendHandleBinding;

extern u8 ts4_rend_binding_ready_d_886EF330(Ts4RendHandleBinding *self);

/* 0x886F31F8: while the bound handle is not ready: with nothing pending clear flag +0x0C and the countdown;
 * otherwise count down and set flag +0x0C when the countdown runs out. */
void ts4_rend_binding_tick_886F31F8(Ts4RendHandleBinding *self)
{
    if (!ts4_rend_binding_ready_d_886EF330(self)) {
        if (self->pending_4 == 0) {
            self->countdown_8 = 0;
            self->enabled_c = 0;
        } else if (--self->countdown_8 <= 0) {
            self->countdown_8 = 0;
            self->enabled_c = 1;
        }
    }
}
