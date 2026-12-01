/* World subsystem, round 9: per-frame countdowns of a minigame controller (plain route, C++ for the
 * vector helpers: the size is recomputed each iteration with an unsigned compare). */
typedef unsigned int u32; typedef unsigned char u8;
struct Q5sWorldTick_Item { int a; int count; int c; };
struct Q5sWorldTick_Vec { Q5sWorldTick_Item *b, *e, *cap;
  inline u32 size() const { return (u32)(e - b); }
  inline Q5sWorldTick_Item &operator[](u32 i) { return b[i]; } };
struct Q5sWorldTick_Flag { char p0[0x65]; u8 b65; };
struct Q5sWorldTick_Mid { char p0[0x10]; Q5sWorldTick_Flag *p10; };
struct Q5sWorldTick_Owner { char p0[0x44]; Q5sWorldTick_Mid *p44; };
struct Q5sWorldTick_State { char p0[0x3a]; u8 b3a, b3b; char p3c[0x2d]; u8 b69; char p6a[0x7c]; u8 bE6; };
struct Q5sWorldTick {
    void *p0; Q5sWorldTick_Owner *owner; Q5sWorldTick_Vec v; char p14[0x14]; Q5sWorldTick_State *st;
    char p2c[0x40]; int t6c, t70, t74; char p78[0x82]; u8 bFA;
};
extern "C" void ts4_world_tick_countdowns_888C4458(Q5sWorldTick *self)
{
    for (u32 i = 0; i < self->v.size(); i++)
        self->v[i].count--;
    if (self->t6c != 0) {
        if (self->st->bE6 && self->t6c > 15) self->t6c = 15;
        if (self->t6c == 15) self->owner->p44->p10->b65 = 1;
        if (self->t6c == 6) {
            self->st->b3b = 0; self->st->b69 = 1; self->st->b3a = 1;
            self->owner->p44->p10->b65 = 0;
        }
        self->t6c--;
    }
    if (self->t70 != 0) {
        if (self->st->bE6 && self->t70 > 15) self->t70 = 15;
        if (self->t70 == 15) self->owner->p44->p10->b65 = 1;
        if (self->t70 == 6) {
            self->st->b3b = 1; self->st->b69 = 1; self->st->b3a = 1;
            self->owner->p44->p10->b65 = 0;
            self->bFA = 0;
        }
        self->t70--;
    }
    if (self->t74 > -1) self->t74--;
}
