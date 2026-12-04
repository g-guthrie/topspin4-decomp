/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): take a free IO request slot from the file-system request queue
 * (eng subsystem, Q5S round 3; caller ts4_io_run_request_88630C90 in pr3_file_io.c).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_ioreq_take.json.
 *
 * Under the queue lock (+0x146C, vtable slots 1/2) the first request with status 0 in the sync pool
 * (6 x 0x23C at +0x30) or the async pool (3 x 0x23C at +0xD98) gets status 2 and is returned; 0 if none.
 * `end != it` with `end` defined first gives the cmplw order; assigning `r` in each loop's found arm
 * (conditional-arm uses) ranks the r/async web above the lock pointer (r30 vs r29).
 */
typedef unsigned char u8;

struct Ts4IoLock {
    virtual void s0();
    virtual void Lock();                         /* +0x4 */
    virtual void Unlock();                       /* +0x8 */
};

struct Ts4IoReq {
    int state;                                   /* +0x000 0 = free, 2 = taken */
    char pad_004[0x238];
};

struct Ts4IoQueue {
    char pad_000[0x30];
    Ts4IoReq sync[6];                            /* +0x030 */
    Ts4IoReq async[3];                           /* +0xD98 */
    char pad_144c[0x20];
    Ts4IoLock lock;                              /* +0x146C */
};

/* Swing_DLL.xex 0x8860EC68 */
extern "C" Ts4IoReq *ts4_io_take_free_request_8860EC68(Ts4IoQueue *q, u8 async)
{
    q->lock.Lock();
    Ts4IoReq *r = 0;
    if (!async) {
        Ts4IoReq *end = q->sync + 6;
        for (Ts4IoReq *it = q->sync; end != it; ++it)
            if (it->state == 0) { r = it; r->state = 2; break; }
    } else {
        Ts4IoReq *end = q->async + 3;
        for (Ts4IoReq *it = q->async; end != it; ++it)
            if (it->state == 0) { r = it; r->state = 2; break; }
    }
    q->lock.Unlock();
    return r;
}
