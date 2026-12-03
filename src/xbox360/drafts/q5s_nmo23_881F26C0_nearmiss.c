/*
 * DRAFT (q5s_nmo23, near miss): fn_881F26C0, release an array of n counted pointers and null each slot.
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo23_881F26C0_nearmiss.c
 *        fn_881F26C0=0x881F26C0 --flags /Oc   -> FAIL, size 0x88 vs 0x84
 * Blocker: target's inline interlocked decrement computes `addi r9,r3,4; lwarx r11,r0,r9` and
 * compares r11 directly; every form here gives `addi r11; lwarx r10; ...; mr r11,r10; cmpwi r10`
 * (one extra `mr`). Loop shape, null test and the vtable+8 destroy call already match.
 * Tried: direct `*c` uses (21 off); named local o (below, 19 off); `!_InterlockedDecrement`;
 * inline release helper; C++ with extern "C"; raw `(volatile long *)((char *)o + 4)`.
 * Not tried: inlining an LTCG-context release function, other intrinsics.
 */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
struct Q5sNmo23RdObj;
typedef struct Q5sNmo23RdVt {
    void *s0, *s4;
    void (*destroy)(struct Q5sNmo23RdObj *self);
} Q5sNmo23RdVt;
typedef struct Q5sNmo23RdObj {
    const Q5sNmo23RdVt *vt;
    volatile long refs;
} Q5sNmo23RdObj;

void fn_881F26C0(Q5sNmo23RdObj **p, u32 n)
{
    Q5sNmo23RdObj **c;
    Q5sNmo23RdObj *o;
    for (; n != 0; ) {
        c = p;
        --n;
        ++p;
        o = *c;
        if (o) {
            if (_InterlockedDecrement(&o->refs) == 0)
                o->vt->destroy(o);
            *c = 0;
        }
    }
}
