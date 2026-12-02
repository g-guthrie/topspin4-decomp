/* Swing_DLL.xex 0x8819A0B0 / 0x8819A508: constructors of the two fixed-size block pools
 * Q5sNmo5Pool<32,16> (vtable lbl_880DD780) and Q5sNmo5Pool<16,32> (vtable lbl_880DD798).
 * Layout: header (+0x04..+0x1F), N buckets of 0x38 bytes from +0x20 (bucket vtable lbl_880DCF30, critical
 * section at +8, block size (G*(i+1)+0x13)&~3 at +0x2C, growth 10 then 50 at +0x30), then the pool lock
 * (vtable lbl_880D1F0C, critical section at +4). The header stores self last.
 * Route: LTCG /Oc with pp1_pool_primer.c. The vtables are written as explicit words (the pool's through a
 * base so it is stored before the members are built) so the shared lbl_ vtables keep their names. The header's last word (+0x1C) is cleared through a pointer to the
 * field (nm lever N); a direct store leaves `mr r28,r3` / `addi r31,r3,0x20` after the header block (6 off). */
extern "C" void RtlInitializeCriticalSection(void *cs);
extern "C" const char lbl_880DD780[];
extern "C" const char lbl_880DD798[];
extern "C" const char lbl_880DCF30[];
extern "C" const char lbl_880D1F0C[];

struct Q5sNmo5PoolCritSec { unsigned int w[7]; };

struct Q5sNmo5PoolBucket {
    const void *vt;
    unsigned int f04;
    Q5sNmo5PoolCritSec cs;
    unsigned int f24, f28, size, grow, f34;
    Q5sNmo5PoolBucket()
    {
        vt = lbl_880DCF30;
        f04 = 0;
        RtlInitializeCriticalSection(&cs);
        f24 = 0;
        f28 = 0;
        size = 4;
        grow = 10;
        f34 = 0;
    }
};

struct Q5sNmo5PoolLock {
    const void *vt;
    Q5sNmo5PoolCritSec cs;
    Q5sNmo5PoolLock() { vt = lbl_880D1F0C; }
};

struct Q5sNmo5PoolHdr {
    unsigned int f04;
    void *self;
    unsigned int f0c, f10, f14;
    unsigned short f18, f1a;
    unsigned int f1c;
    Q5sNmo5PoolHdr()
    {
        self = 0;
        f14 = 2;
        f0c = 0;
        f10 = 0;
        f18 = 0;
        f1a = 0;
        {
            unsigned int *p = &f1c;
            *p = 0;
        }
    }
};

struct Q5sNmo5PoolVtbl {
    const void *vt;
    Q5sNmo5PoolVtbl(const void *v) : vt(v) {}
};

template <int N, int G> struct Q5sNmo5Pool : Q5sNmo5PoolVtbl {
    Q5sNmo5PoolHdr hdr;
    Q5sNmo5PoolBucket buckets[N];
    Q5sNmo5PoolLock lock;
    Q5sNmo5Pool();
};

template <> Q5sNmo5Pool<32, 16>::Q5sNmo5Pool() : Q5sNmo5PoolVtbl(lbl_880DD780)
{
    RtlInitializeCriticalSection(&lock.cs);
    for (int i = 0; i < 32; ++i) {
        buckets[i].size = (16 * (i + 1) + 0x10 + 3) & ~3;
        buckets[i].grow = 50;
    }
    hdr.self = this;
}

template <> Q5sNmo5Pool<16, 32>::Q5sNmo5Pool() : Q5sNmo5PoolVtbl(lbl_880DD798)
{
    RtlInitializeCriticalSection(&lock.cs);
    for (int i = 0; i < 16; ++i) {
        buckets[i].size = (32 * (i + 1) + 0x10 + 3) & ~3;
        buckets[i].grow = 50;
    }
    hdr.self = this;
}
