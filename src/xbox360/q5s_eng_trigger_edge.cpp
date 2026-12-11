/* Swing_DLL.xex 0x886095B8: digital-trigger sister of the analogue axis edge classifier
   (0x886094C8). A trigger is ignored until it has once been seen released (value 0); after
   that, crossing up through the press threshold sets `pressed`, falling through the release
   threshold sets `released`, otherwise both clear and the 10-bit hold counter saturates. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct EngTrigState {
    u16 value : 8;
    u16 released : 1;
    u16 pressed : 1;
    u16 other : 6;
    u16 count : 10;
    u16 low : 6;
} EngTrigState;

struct EngTrigs {
    char pad0[0x30];
    EngTrigState trig[12];
    u8 press_at[12];
    u8 release_at[12];
    u8 armed[12];
    void edge(int idx, u8 v);
};

void EngTrigs::edge(int idx, u8 v)
{
    EngTrigs *self = this;
    EngTrigState *e;
    u8 lo;
    u8 hi;
    if (!self->armed[idx])
        self->armed[idx] = (v == 0);
    if (!self->armed[idx])
        return;
    lo = self->press_at[idx];
    hi = self->release_at[idx];
    e = &self->trig[idx];
    if (e->value < lo && v >= lo) {
        e->count = 0;
        e->pressed = 1;
        e->released = 0;
        e->value = v;
    } else if (e->value > hi && v <= hi) {
        e->count = 0;
        e->pressed = 0;
        e->released = 1;
        e->value = v;
    } else {
        e->pressed = 0;
        e->released = 0;
        e->value = v;
        e->count += (e->count != 0x3FF);
    }
}
