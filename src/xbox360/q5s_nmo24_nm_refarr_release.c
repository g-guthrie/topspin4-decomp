/* Release an array of n intrusive ref-counted pointers and null each slot (q5s_nmo24).
 * Route: LTCG, /Oc. The release goes through an inline helper taking the object pointer as an
 * expression argument (`rel(*p)`): with a named local copy (`o = *p; ... &o->refs`) MSVC decrements
 * in r10 and adds a `mr r11,r10` the target does not have.
 * Name kept as fn_881F26C0: several existing sources call it by that name. */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct Q5sNmo24RaObj;
typedef struct Q5sNmo24RaVt {
    void *s0, *s4;
    void (*destroy)(struct Q5sNmo24RaObj *self);    /* slot 2 (+0x08) */
} Q5sNmo24RaVt;
typedef struct Q5sNmo24RaObj {
    const Q5sNmo24RaVt *vt;
    volatile long refs;                             /* +0x04 */
} Q5sNmo24RaObj;

static __inline void q5s_nmo24_ra_release(Q5sNmo24RaObj *o)
{
    if (_InterlockedDecrement(&o->refs) == 0)
        o->vt->destroy(o);
}

/* 0x881F26C0 */
void fn_881F26C0(Q5sNmo24RaObj **e, u32 n)
{
    while (n) {
        Q5sNmo24RaObj **p = e;
        --n;
        ++e;
        if (*p) {
            q5s_nmo24_ra_release(*p);
            *p = 0;
        }
    }
}
