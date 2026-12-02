/* nmo5 2026-12-02: MATCHED (both 0x8819A0B0 and sister 0x8819A508) in src/xbox360/q5s_nmo5_nm_pool_ctor.cpp (LTCG /Oc + pp1): header order self, f14, f0c, f10, f18, f1a, then f1c through a pointer to the field (lever N; found by a 128-way pointer/direct grid); this draft can go. */
/* nearmiss: 6 off; target schedules `mr r28,r3` / `addi r31,r3,0x20` between the Hdr stores
 * (after the vptr store); every Hdr store order tried (and perm_auto, 148 candidates) keeps them after the
 * header block. Concrete blocker: needs the original Hdr declaration (likely a base class with its
 * own out-of-line-inlined ctor in the original header). Sister 0x8819A508 = Pool<16,32>
 * (vtable lbl_880DD798, lock at +0x3A0), same shape.
 * 0x8819A0B0: Pool<32,16>::Pool()  (vtable lbl_880DD780; bucket vtable lbl_880DCF30; lock vtable lbl_880D1F0C)
 * check: python3 tools/fn_check_ltcg.py <this> '??0?$Pool@$0CA@$0BA@@@QAA@XZ=0x8819A0B0' --flags /Oc --auto-context */
extern "C" void RtlInitializeCriticalSection(void *cs);
struct CritSec { unsigned int w[7]; };
struct PoolBucket {
    unsigned int f04;
    CritSec cs;
    unsigned int f24, f28, size, f30, f34;
    PoolBucket() : f04(0) { RtlInitializeCriticalSection(&cs); f24 = 0; f28 = 0; size = 4; f30 = 10; f34 = 0; }
    virtual void m0();
};
struct PoolLock {
    CritSec cs;
    PoolLock() {}
    virtual void m0();
};
template <int N, int G> struct Pool {
    struct Hdr {
        unsigned int f04;
        void *self;
        unsigned int f0c, f10, f14;
        unsigned short f18, f1a;
        unsigned int f1c;
        Hdr() { f14 = 2; self = 0; f0c = 0; f10 = 0; f18 = 0; f1a = 0; f1c = 0; }
    } hdr;
    PoolBucket buckets[N];
    PoolLock lock;
    Pool()
    {
        RtlInitializeCriticalSection(&lock.cs);
        for (int i = 0; i < N; ++i) {
            buckets[i].size = (G * (i + 1) + 0x10 + 3) & ~3;
            buckets[i].f30 = 50;
        }
        hdr.self = this;
    }
    virtual void m0();
};
template struct Pool<32, 16>;
