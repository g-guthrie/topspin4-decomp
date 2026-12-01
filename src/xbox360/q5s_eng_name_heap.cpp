/* 0x881BB2C8: std::__push_heap over 0x94-byte named records {char name[0x80]; u32 x80, x84; key {lo, mid, hi}}
 * ordered lexicographically by key (hi, then mid, then lo, all unsigned). value arrives by hidden reference. */
typedef unsigned int u32;
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif

struct EngNameKey {
    u32 lo;  /* +0x88 */
    u32 mid; /* +0x8C */
    u32 hi;  /* +0x90 */
};

struct EngNameRec {
    char name[0x80];
    u32 x80;
    u32 x84;
    EngNameKey key;

    EngNameRec &operator=(const EngNameRec &o)
    {
        memcpy(name, o.name, sizeof(name));
        x80 = o.x80;
        x84 = o.x84;
        key = o.key;
        return *this;
    }
};

static inline bool operator<(const EngNameKey &a, const EngNameKey &b)
{
    if (a.hi < b.hi) return true;
    if (a.hi == b.hi) {
        if (b.mid > a.mid) return true;
        if (a.mid == b.mid) return a.lo < b.lo;
    }
    return false;
}

extern "C" void ts4_namerec_push_heap_881BB2C8(EngNameRec *first, int hole, int top, const EngNameRec &value)
{
    for (int parent = (hole - 1) / 2; hole > top && first[parent].key < value.key; parent = (hole - 1) / 2) {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}
