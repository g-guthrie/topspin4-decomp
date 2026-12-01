/* Swing_DLL.xex 0x886094C8: feeds a new signed 16-bit value to one of six analogue axes and
   classifies the edge against the axis' press / release thresholds (by magnitude): crossing up
   through the press threshold sets `pressed`, falling through the release threshold sets
   `released`; otherwise both clear and the 10-bit hold counter saturates at 0x3FF. */
typedef unsigned short u16;
typedef short s16;

typedef struct EngAxisState {
    s16 value;
    u16 released : 1;
    u16 pressed : 1;
    u16 other : 4;
    u16 count : 10;
} EngAxisState;

typedef struct EngAxes {
    char pad0[0x84];
    EngAxisState axis[6];
    u16 press_at[6];
    u16 release_at[6];
} EngAxes;

static __inline u16 eng_abs16(s16 x)
{
    u16 r;
    int t = x;
    if (t >= 0)
        r = (u16)x;
    else
        r = (u16)-t;
    return r;
}

void ts4_axis_edge_886094C8(EngAxes *self, int idx, s16 v)
{
    EngAxisState *e = &self->axis[idx];
    u16 lo = self->press_at[idx];
    u16 hi = self->release_at[idx];
    u16 an = (u16)eng_abs16(v);
    u16 ao = (u16)eng_abs16(e->value);
    if (ao < lo && an >= lo) {
        e->value = v;
        e->count = 0;
        e->pressed = 1;
        e->released = 0;
    } else if (ao > hi && an <= hi) {
        e->value = v;
        e->count = 0;
        e->pressed = 0;
        e->released = 1;
    } else {
        e->value = v;
        e->pressed = 0;
        e->released = 0;
        e->count += (e->count != 0x3FF);
    }
}
