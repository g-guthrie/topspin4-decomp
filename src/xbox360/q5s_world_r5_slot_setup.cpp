/* World subsystem, round 5: hashed slot setup (C++, LTCG, /Oc). Slot finder 0x888D8730 is matched in fk4_000.c. */
#include "include/ts4/ts4.h"
typedef unsigned int u32; typedef unsigned char u8;
struct Q5R5Hash { u32 v; Q5R5Hash(u32 x) : v(x) {}
    Q5R5Hash(const Q5R5Hash &o) : v(o.v) {}
    Q5R5Hash &operator=(const Q5R5Hash &o) { v = o.v; return *this; } };
struct Q5R5Slot { char p0[0x48]; int f48; Q5R5Hash key; char p50[0x11c]; int mode; };
struct Q5R5Slots;
extern "C" Q5R5Slot *ts4_loop_get_u32_off28_888D8730(Q5R5Slots *s, const Q5R5Hash *h);
struct Q5R5Slots {
    Q5R5Slot *find(const Q5R5Hash &h) { return ts4_loop_get_u32_off28_888D8730(this, &h); }
    void setup(int alt, bool single);
};
void Q5R5Slots::setup(int alt, bool single)
{
    Q5R5Hash a = !alt ? Q5R5Hash(0x7623d747) : Q5R5Hash(0x4042a560);
    Q5R5Hash b = !alt ? Q5R5Hash(0x95fddc20) : Q5R5Hash(0x8f455e3e);
    Q5R5Slot *s;
    Q5R5Hash k(0);
    if (single) {
        k = Q5R5Hash(0x07a31a36); s = find(k);
        if (s) {
            s->key = a;
            s->mode = 0;
        }
    } else {
        k = Q5R5Hash(0xd0f0f29d); s = find(k);
        if (s) {
            s->key = a;
            s->f48 = 0;
            s->mode = 5;
        }
        k = Q5R5Hash(0x85a857e1); s = find(k);
        if (s) {
            s->key = b;
            s->f48 = 0;
            s->mode = 1;
        }
    }
}
