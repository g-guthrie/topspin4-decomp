/* World timer table: add the three default timers (0x888D1B90).
 * The function-static key table and its init guard are written by hand with the
 * target's label names (matching-tips: function-local static names). */
typedef unsigned int u32;
struct Q5WKey { u32 v; Q5WKey(u32 x) : v(x) {} Q5WKey &operator=(const Q5WKey &o) { v = o.v; return *this; } };
struct Q5WTimer {
    char pad0[0x44];
    u32 kind;           /* +0x44 */
    u32 rate;           /* +0x48 */
    Q5WKey key;         /* +0x4c */
    char pad50[0x16c - 0x50];
    u32 time;           /* +0x16c */
};                      /* 0x170 bytes */
struct Q5WTimerArr {
    int off; u32 count;
    Q5WTimer *begin() { Q5WTimer *r = 0; if (off != -1) r = (Q5WTimer *)((char *)this + off); return r; }
    Q5WTimer *end() { Q5WTimer *r = 0; if (off != -1) r = (Q5WTimer *)((char *)this + (count * sizeof(Q5WTimer) + off)); return r; }
};
struct Q5WTimerOwner { char pad0[0x24]; Q5WTimerArr *timers; };
extern "C" u32 lbl_88D4BDA0;
extern "C" Q5WKey lbl_88D4BD94[3];
extern "C" void ts4_timers_add_defaults_888D1B90(Q5WTimerOwner *self)
{
    Q5WKey *keys;
    u32 g = lbl_88D4BDA0;
    if (!(g & 1)) {
        lbl_88D4BDA0 = g | 1;
        lbl_88D4BD94[0].v = 0x1FA594C8;
        lbl_88D4BD94[1].v = 0x873CB0F8;
        lbl_88D4BD94[2].v = 0xFACE0FFC;
    }
    keys = lbl_88D4BD94;
    Q5WTimer *p = self->timers->begin();
    Q5WTimer *e = self->timers->end();
    unsigned i;
    for (i = 0; i < 3; i++) {
        for (; p != e; p++) {
            if (p->kind == 0) {
                p->kind = 0x07A31A36;
                p->key = keys[i];
                p->time = 2000;
                p->rate = 50;
                break;
            }
        }
    }
}
