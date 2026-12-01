/* nearmiss: 15 off; callee-saved regs for this and found are swapped (r28/r29). Everything else matches.
 * Tried declaration orders, a C free function, the C++ member form, a __forceinline search helper,
 * `count > found` operand order, and perm_auto --targeted -j1 (301 candidates, no gain).
 * Check: fn_check_ltcg.py <this> "?Lookup@EngRelOwner@@QAAHPBIPAUEngRelLookup@@@Z=0x8860B920" --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* q5s_eng_relarr12_bsearch.cpp -- binary search of a sorted self-relative array of 12-byte records
 * by the 32-bit key at +8, filling a lookup result with the owner's context words. */
#include "include/ts4/ts4.h"

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngRelRec12 {
    u32 a;     /* +0x0 */
    u32 b;     /* +0x4 */
    u32 key;   /* +0x8 sort key */
} EngRelRec12;

typedef struct EngRelLookup {
    u32 x34;              /* +0x0 owner +0x34 */
    EngRelRec12 *rec;     /* +0x4 */
    u32 x1c;              /* +0x8 */
    u32 x20;              /* +0xc */
    u32 x24;              /* +0x10 */
    int index;            /* +0x14 -1 when not found */
} EngRelLookup;

typedef struct EngRelOwner {
    u8 pad00[0x1c];
    u32 x1c;              /* +0x1c */
    u32 x20;              /* +0x20 */
    u32 x24;              /* +0x24 */
    u32 pad28;
    Ts4RelArray *table;   /* +0x2c sorted EngRelRec12 records */
    u32 pad30;
    u32 x34;              /* +0x34 */

    int Lookup(const u32 *key, EngRelLookup *out);
} EngRelOwner;


#define ENG_REC12(t, i) ((EngRelRec12 *)((char *)(t) + ((i) * 12 + (t)->offset)))

/* 0x8860B920 */
int EngRelOwner::Lookup(const u32 *key, EngRelLookup *out)
{
    Ts4RelArray *t = table;
    int lo = 0;
    int hi = t->count - 1;
    int n = t->count;
    int found = -1;
    Ts4RelArray *t2;

    while (lo <= hi) {
        int half = n / 2;
        if (half > 0) {
            int odd = n & 1;
            int mid = lo + (odd ? half : half - 1);
            u32 k = *key;
            u32 rk = ENG_REC12(t, mid)->key;
            if (k == rk) {
                found = mid;
                break;
            }
            if (k < rk) {
                hi = mid - 1;
                n = odd ? half : half - 1;
            } else {
                lo = mid + 1;
                n = half;
            }
        } else {
            if (n > 0)
                found = ENG_REC12(t, lo)->key == *key ? lo : -1;
            break;
        }
    }
    out->index = found;
    if (found >= 0) {
        t2 = table;
        if (t2->count > found) {
            out->rec = ENG_REC12(t2, found);
            out->x34 = x34;
            out->x1c = x1c;
            out->x20 = x20;
            out->x24 = x24;
            return 1;
        }
    }
    return 0;
}
