/* near-miss 0x8866B738 (plain /Oc): 76 instructions off, same size, same control flow. Open: register numbering (target keeps owner in r9), out->release_pending load hoisted above the float store, li 0 placement. Restrict out-pointer variant got worse (95). */
/* 0x8866B738: select a release stamp by latched stroke (A/B/X/Y) and
 * subtract the last launch frame. The caller separately copies S+0xD08. */
typedef unsigned int u32;
typedef struct ShotLatch { char p[0x18]; u32 shot_id; char p2[0x2c - 0x1c]; int release_frame[4]; } ShotLatch;
typedef struct Rally { char p[0x68]; int last_launch; } Rally;
typedef struct Team { char p[0x24]; Rally *rally; } Team;
typedef struct SwOut { char p[0x6f1]; unsigned char release_pending; char p2[0xcf8 - 0x6f2]; float press_offset; float release_offset; } SwOut;
typedef struct SwOwner { char p[0x10]; unsigned char human; char p2[0x4c - 0x11]; Team *team; ShotLatch *latch; char p3[0x74 - 0x54]; SwOut *out; } SwOwner;
typedef struct SwState { char p[0x1c]; SwOwner *owner; } SwState;
extern float g_ts4_event_value;
static __inline void set_offset(SwState *s, int release_frame)
{
    s->owner->out->release_offset = (float)(release_frame - s->owner->team->rally->last_launch);
}
void fn_8866B738(SwState *s)
{
    SwOwner *o = s->owner;
    if (o->human) {
        ShotLatch *e = o->latch;
        u32 k = e->shot_id;
        if (k == 0xF578057Au) { set_offset(s, e->release_frame[0]); o->out->release_pending = 0; return; }
        if (k == 0xD9FA1B37u) { set_offset(s, e->release_frame[1]); o->out->release_pending = 0; return; }
        if (k == 0xFC6F57A1u) { set_offset(s, e->release_frame[2]); o->out->release_pending = 0; return; }
        if (k == 0xC718DAAAu) { set_offset(s, e->release_frame[3]); o->out->release_pending = 0; return; }
    } else {
        o->out->press_offset = g_ts4_event_value;
    }
    o->out->release_pending = 0;
}
