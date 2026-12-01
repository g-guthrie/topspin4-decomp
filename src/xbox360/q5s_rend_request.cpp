/* Renderer: run the pending request of a request owner. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Ts4RendPendingReq {
    u32 arg_0;          /* +0x00 V 886FCC50: second argument of the run call */
    char pad_0004[4];
    u32 arg_8;          /* +0x08 V 886FCC50: third argument */
};
struct Ts4RendReqTarget {
    char pad_0000[0x14];
    void *f_14;                 /* +0x14 V 886FCC50: must be set */
    char pad_0018[4];
    Ts4RendPendingReq *pending; /* +0x1C V 886FCC50: cleared after the run */
};
struct Ts4RendReqOwner {
    char pad_0000[0x34];
    Ts4RendReqTarget *target;   /* +0x34 V 886FCC50 */
    u32 f_38;                   /* +0x38 V 886FCC50 */
    u32 f_3C;                   /* +0x3C V 886FCC50: set from f_38 before the run */
};

extern "C" u8 ts4_loop_get_u32_off44_886FCB88(Ts4RendReqOwner *self, u32 a, u32 b);

/* 0x886FCC50: when the target exists, has +0x14 set and holds a pending request, copy +0x38 to +0x3C, run
 * the request (0x886FCB88), clear it and return whether the run succeeded; otherwise 0.
 * The int-typed intermediate is needed: the result is narrowed again (clrlwi r3,r11,24) after the clear. */
extern "C" u8 ts4_rend_run_pending_request_886FCC50(Ts4RendReqOwner *self)
{
    Ts4RendReqTarget *t = self->target;
    u8 r = 0;
    if (t && t->f_14 && t->pending) {
        self->f_3C = self->f_38;
        int ok = ts4_loop_get_u32_off44_886FCB88(self, t->pending->arg_0, t->pending->arg_8) != 0;
        t->pending = 0;
        r = (u8)ok;
    }
    return r;
}
