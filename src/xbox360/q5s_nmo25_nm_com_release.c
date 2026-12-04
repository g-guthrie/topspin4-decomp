/* COM-style Release for a singleton object: on the last reference destroy it
 * and clear the global instance word.
 * Route: ltcg, /O1 (the unit sits in the /O1 region with d3b_o1_000.c;
 * /Oc and /O2 pick different registers, 3 instructions off).
 * The name stays fn_884F6FA8: d3b_o1_000.c references it by that name. */
typedef unsigned long q5s_nmo25_cr_ul;

extern long _InterlockedDecrement(volatile long *value);
extern long _InterlockedExchange(volatile long *target, long value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, _InterlockedExchange)
#endif

typedef struct Q5sNmo25CrCom {
    void *vt;
    volatile long refs; /* +0x04 */
} Q5sNmo25CrCom;

extern volatile long lbl_88D270B0;               /* singleton instance word */
extern void fn_884F6E30(Q5sNmo25CrCom *self);    /* destroy */

/* 0x884F6FA8 */
q5s_nmo25_cr_ul fn_884F6FA8(Q5sNmo25CrCom *self)
{
    q5s_nmo25_cr_ul r = (q5s_nmo25_cr_ul)_InterlockedDecrement(&self->refs);
    if (r == 0) {
        fn_884F6E30(self);
        _InterlockedExchange(&lbl_88D270B0, 0);
    }
    return r;
}
