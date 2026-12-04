/* Two small /O1-region helpers (d3b/fk3 o1 units): a pool drain that frees
 * every queued entry and drops a held reference, and a refcounted lazy init.
 * Route: ltcg, /O1 (/Oc picks different registers and block order).
 * Names stay fn_: fk3_000.c calls fn_885AA208; d2c_asm2c_o1_88451E90.c and
 * fk2_o1_002.c call fn_88593B18.
 * Lever: the increment result is compared unsigned (cmplwi), so the
 * _InterlockedIncrement result is cast to unsigned long before `== 1`. */
typedef unsigned int q5s_nmo25_op_u32;

extern long _InterlockedDecrement(volatile long *value);
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, _InterlockedIncrement)
#endif

typedef struct Q5sNmo25OpPool { q5s_nmo25_op_u32 w[4]; } Q5sNmo25OpPool;
typedef struct Q5sNmo25OpInner {
    char pad[0x30];
    void *tbl;                          /* +0x30 */
} Q5sNmo25OpInner;
typedef struct Q5sNmo25OpOwner {
    char pad[8];
    volatile long *held;                /* +0x08 */
    char padc[4];
    Q5sNmo25OpInner *inner;             /* +0x10 */
    Q5sNmo25OpPool pool;                /* +0x14 */
} Q5sNmo25OpOwner;

typedef struct Q5sNmo25OpDev {
    char pad[0xc];
    volatile long refs;                 /* +0x0C */
    char pad10[0x54 - 0x10];
    char cs[0x1c];                      /* +0x54 critical section */
} Q5sNmo25OpDev;

extern q5s_nmo25_op_u32 *fn_8859D5A8(Q5sNmo25OpPool *p);
extern void ts4_get_u32_off3ea0_88594050(void *tbl, q5s_nmo25_op_u32 key);
extern void ts4_pool_free_885B72F0(void *p);
extern void ts4_pool1_clear_88599CF8(Q5sNmo25OpPool *p);
extern void RtlInitializeCriticalSection(void *cs);
extern long fn_88593848(Q5sNmo25OpDev *d, int a);

/* 0x885AA208: pop and release every pooled key, drop the held ref, clear the pool. */
void fn_885AA208(Q5sNmo25OpOwner *self)
{
    q5s_nmo25_op_u32 *e;
    while ((e = fn_8859D5A8(&self->pool)) != 0) {
        ts4_get_u32_off3ea0_88594050(self->inner->tbl, *e);
        ts4_pool_free_885B72F0(e);
    }
    if (self->held) {
        _InterlockedDecrement(self->held);
        self->held = 0;
    }
    ts4_pool1_clear_88599CF8(&self->pool);
}

/* 0x88593B18: first reference initialises the lock and runs setup; undo the ref on failure. */
long fn_88593B18(Q5sNmo25OpDev *d)
{
    long hr = 0;
    if ((unsigned long)_InterlockedIncrement(&d->refs) == 1) {
        RtlInitializeCriticalSection(d->cs);
        hr = fn_88593848(d, 0);
        if (hr < 0)
            _InterlockedDecrement(&d->refs);
    }
    return hr;
}
