/* 0x888D4EF8: 1 when the a/b id vectors are both non-empty and some 0x10-byte slot set in the set vector has a pending slot.
   The callee is declared __declspec(noinline) so LTCG keeps the call (the original callee is a leaf that leaves r4/r5 alone). */
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#define __declspec(x)
#endif
typedef struct Q5Pend10 { char raw[0x10]; } Q5Pend10;
typedef struct Q5PendVec { Q5Pend10 *first; Q5Pend10 *last; Q5Pend10 *cap; } Q5PendVec;
typedef struct Q5PtrVec { void **first; void **last; void **cap; } Q5PtrVec;
typedef struct Q5PendSets {
    Q5PendVec sets;         /* 0x00 */
    Q5PtrVec a;             /* 0x0c */
    Q5PtrVec b;             /* 0x18 */
} Q5PendSets;
extern __declspec(noinline) unsigned char ts4_slotset_has_pending_888CA680(Q5Pend10 *o);

static __forceinline u8 q5_ready(Q5PendSets *s) { return s->a.first != s->a.last && s->b.first != s->b.last; }

unsigned char ts4_pendsets_any_pending_888D4EF8(Q5PendSets *self)
{
    u8 any = 0;
    if (q5_ready(self)) {
        Q5Pend10 *last = self->sets.last;
        Q5Pend10 *it = self->sets.first;
        for (; last != it; it++) {
            if (ts4_slotset_has_pending_888CA680(it)) {
                any = 1;
                break;
            }
        }
    }
    return any;
}
