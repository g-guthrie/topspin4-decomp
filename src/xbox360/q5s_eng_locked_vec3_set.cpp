/* Three 12-byte vectors set under an embedded lock object (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

struct Ts4Word3 { u32 x, y, z; };                /* copied as words */

struct Ts4SyncLock {
    virtual void slot0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};

struct Ts4Triple {                               /* at +0x30 of the owner */
    Ts4Word3 a;                                  /* +0x00 */
    char pad_0c[0xC];
    Ts4Word3 c;                                  /* +0x18 */
    Ts4Word3 b;                                  /* +0x24 */
    void Set(const Ts4Word3 &na, const Ts4Word3 &nb, const Ts4Word3 &nc) { a = na; b = nb; c = nc; }
};

struct Ts4LockedTriple {
    char pad_00[0x30];
    Ts4Triple t;                                 /* +0x30 */
    char pad_60[0x24];
    Ts4SyncLock lock;                            /* +0x84 */
};

/* 0x88636FA0 */
extern "C" void ts4_locked_triple_set_88636FA0(Ts4LockedTriple *o, const Ts4Word3 *na, const Ts4Word3 *nb,
                                              const Ts4Word3 *nc)
{
    o->lock.Lock();
    o->t.Set(*na, *nb, *nc);
    o->lock.Unlock();
}
