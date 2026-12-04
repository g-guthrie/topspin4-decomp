/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): rank ordering predicate with a tie-break on the current entry
 * (eng subsystem, Q5S round 3). Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_rank_less.json.
 *
 * `bool r = a < b; if (r) return r; if (a != b) return r;` gives the subfc/eqv/addze materialised signed
 * compare. The tie-break holds a counted reference (inline _InterlockedIncrement, release through
 * ts4_if_atomic_interlocked_dec_881876D0) to the current entry while comparing it with b.
 */
extern "C" long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif

struct Ts4RcObj {
    const void *vt;                              /* +0x00 */
    volatile long rc;                            /* +0x04 */
};
struct Ts4RankOwner {
    char pad_000[0x50];
    Ts4RcObj *cur;                               /* +0x50 current entry */
};
struct Ts4RankSet {
    char pad_000[0x6C];
    Ts4RankOwner *owner;                         /* +0x6C */
};
struct Ts4Ranked {
    char pad_000[0xA0];
    int rank;                                    /* +0xA0 */
};

extern "C" Ts4RankSet *lbl_88D41FC4;
extern "C" long ts4_if_atomic_interlocked_dec_881876D0(Ts4RcObj *p);

struct Ts4RcRef {
    Ts4RcObj *p;
    Ts4RcRef(Ts4RcObj *o) : p(o) { if (p) _InterlockedIncrement(&p->rc); }
    ~Ts4RcRef() { if (p) ts4_if_atomic_interlocked_dec_881876D0(p); }
};

/* Swing_DLL.xex 0x881E79D8 */
extern "C" bool ts4_rank_less_881E79D8(const Ts4Ranked *a, const Ts4Ranked *b)
{
    bool r = a->rank < b->rank;
    if (r)
        return r;
    if (a->rank != b->rank)
        return r;
    Ts4RcRef cur(lbl_88D41FC4->owner->cur);
    return cur.p == (const void *)b;
}
