/* nmo5 2026-12-02: 9 -> 2 off (LTCG /Oc + pp1); body below. The handle ctor assigns the four floats, then vec2 (plain struct, assigned in the body), then f20, which gives the target store merge 28,2c,48,30,4c,34,50,44; vec.c is cleared through a pointer to the field (lever N, needed for the prologue). Left: mtctr (slot loop count) vs stw 0x50 swapped. Tried on top: f20 before vec2 (5), vec2 interleaved with the floats in 3 orders (2), explicit for/do slot loops (2), z vs direct global (2), lever N on every other store as singles plus 170 random masks over 22 stores (best 2), Vec4 sub-object ctor (18), base-class split (33). */
/* nearmiss: 9 off (LTCG /Oc, pool primer, symbol ??0TS4Element880F4850@@QAA@XZ); only scheduling: target interleaves handle floats 28/2c with 48, 30, 4c, 34, then mtctr, 50, 44; ours emits 48, mtctr, 4c, 50 before the floats. Blocker: true layout of +0x3c..+0x58 unknown (owner dtor 0x886B14E0 gives the handle as 0x18 bytes, which then yields the wrong size). */
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" const float g_ts4_event_value;
static inline void release_owned(void **pp) { if (*pp) ts4_destroy_owned_object(*pp); }
struct Vec3P { void *b, *e, *c; Vec3P() { b = 0; e = 0; { void * *p_ = &c; *p_ = 0; } } };
struct Vec3Q { void *b, *e, *c; };
struct Pair { int a, b; Pair() : a(0), b(0) {} };
struct Slot30 { int a, b, c; char rest[0x24]; Slot30() : a(0), b(0), c(0) {} };
struct TS4OwnerHandle880D7604 {
    float v[4];
    Vec3P vec;
    int f20;
    Vec3Q vec2;
    TS4OwnerHandle880D7604() {
        float z = g_ts4_event_value;
        v[0] = z; v[1] = z; v[2] = z; v[3] = z;
        vec2.b = 0; vec2.e = 0; vec2.c = 0;
        f20 = 0;
    }
    virtual ~TS4OwnerHandle880D7604() { release_owned(&vec.b); }
};
struct TS4Element880F4850 {
    TS4Element880F4850();
    virtual ~TS4Element880F4850() {}
    unsigned char active;
    Pair p08;
    int f10[5];
    TS4OwnerHandle880D7604 handle;
    int pad54, pad58;
    Slot30 slots[20];
};
TS4Element880F4850::TS4Element880F4850()
{
    f10[0] = 0; f10[1] = 0; f10[2] = 0; f10[3] = 0; f10[4] = 0;
    active = 0;
}
