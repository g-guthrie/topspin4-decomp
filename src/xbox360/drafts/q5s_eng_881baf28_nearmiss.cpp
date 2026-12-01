/* nearmiss: 42 off; concrete blocker: the target keeps two induction pointers (next in r28 and next+0x8C in r31, both stepped by -0x94) and addresses the key and f80/f84 through r31; this source strength-reduces to one pointer at next+0x124 and the key copy is not done through key pointers. memcpy call, compare order and loop shape line up. Check: ts4_key3_linear_insert_881BAF28=0x881baf28, context pp1_pool_primer.c. */
/* Swing_DLL.xex 0x881BAF28: SGI __unguarded_linear_insert for 0x94-byte records ordered by the
   (+0x90, +0x8C, +0x88) key (the order of ts4_if_get_u32_off90_881BAB28, inlined here); val is
   passed by value. The key has a user copy-assignment, so records copy memberwise. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif

struct EngK3Key {
    u32 a;
    u32 b;
    u32 c;
    EngK3Key &operator=(const EngK3Key &o)
    {
        a = o.a;
        b = o.b;
        c = o.c;
        return *this;
    }
};

static inline bool operator<(const EngK3Key &x, const EngK3Key &y)
{
    u32 yv = y.c;
    u32 xv = x.c;
    if (xv < yv)
        return true;
    if (xv == yv) {
        yv = y.b;
        xv = x.b;
        if (xv < yv)
            return true;
        if (xv == yv)
        {
            xv = x.a;
            yv = y.a;
            return xv < yv;
        }
    }
    return false;
}

struct EngK3Rec {
    u8 data[0x80];
    u32 f80;
    u32 f84;
    EngK3Key key;
    EngK3Rec &operator=(const EngK3Rec &o)
    {
        memcpy(data, o.data, sizeof(data));
        f80 = o.f80;
        f84 = o.f84;
        key = o.key;
        return *this;
    }
};

extern "C" void ts4_key3_linear_insert_881BAF28(EngK3Rec *last, const EngK3Rec &val)
{
    EngK3Rec *next = last;
    --next;
    while (val.key < next->key) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
