/* Release loops over arrays of elements holding an intrusive ref-counted pointer (eng subsystem, Q5S round 3). */
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

/* Intrusive ref-counted object: count at +0x4, slot 2 (+0x08) destroys it (same body as Release 0x881876D0). */
struct Ts4RefObj {
    virtual void slot0();
    virtual void slot1();
    virtual void destroy();
    volatile long refs;                              /* +0x04 */
    long release()
    {
        long c = _InterlockedDecrement(&refs);
        if (c == 0)
            destroy();
        return c;
    }
};

struct Ts4RefElem24 {
    unsigned int a, b;                               /* +0x00 */
    Ts4RefObj *ref;                                  /* +0x08 */
    unsigned int c, d, e;                            /* +0x0C */
};

/* 0x881C23E8: for n 24-byte elements, drop the reference at +0x8 (destroy at zero) and clear it. */
extern "C" void ts4_ref_elem24_release_n_881C23E8(Ts4RefElem24 *e, unsigned int n)
{
    while (n) {
        Ts4RefElem24 *p = e;
        --n;
        ++e;
        if (p->ref) {
            p->ref->release();
            p->ref = 0;
        }
    }
}
