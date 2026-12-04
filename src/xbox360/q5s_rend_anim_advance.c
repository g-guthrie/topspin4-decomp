/* Renderer object of vtable lbl_880F2C00 / lbl_880F3018, slot 29: advance an animation track by whole
 * frames until its frame counter is no longer negative. Each step first runs the repeat step (slot 32,
 * anim_step_repeat 0x886F2520) when the track is active, then recomputes the active flag.
 * Plain route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

/* Same record as `Anim` in me_anim_step_repeat_886F2520.c. */
typedef struct Ts4RendAnimTrack {
    u8 pad_0000[0x30];
    float frame;        /* +0x30 V 886EEC48 886F2520 */
    u8 pad_0034[4];
    float end_frame;    /* +0x38 V 886EEC48 */
    u8 active;          /* +0x3C V 886EEC48 */
    u8 pad_003D[3];
    int result;         /* +0x40 V 886EEC48 886F2520 */
    u32 mode;           /* +0x44 V 886EEC48 886F2520: name hash */
} Ts4RendAnimTrack;

struct Ts4RendAnimOwner;
typedef struct Ts4RendAnimOwnerVtbl {
    void *slots_00[0x20];
    void (*step_repeat)(struct Ts4RendAnimOwner *self, Ts4RendAnimTrack *track);   /* +0x80 V 886EEC48 */
} Ts4RendAnimOwnerVtbl;
typedef struct Ts4RendAnimOwner { Ts4RendAnimOwnerVtbl *vt; } Ts4RendAnimOwner;

#define TS4_REND_ANIM_MODE_ALWAYS_ACTIVE 0x3A020D3Cu

static __inline Ts4RendAnimTrack *ts4_rend_anim_me(Ts4RendAnimTrack *a) { return a; }

/* 0x886EEC48 */
int ts4_rend_anim_advance_886EEC48(Ts4RendAnimOwner *o, Ts4RendAnimTrack *a)
{
    do {
        if (a->active)
            o->vt->step_repeat(o, a);
        ts4_rend_anim_me(a)->frame += 1.0f;
        a->active = a->mode == TS4_REND_ANIM_MODE_ALWAYS_ACTIVE || a->frame < a->end_frame;
    } while (a->frame < 0.0f);
    return a->result;
}
