/* Scoped animation worker (0xC0 bytes on the stack of ts4_run_scoped_worker_886E39A8): init
 * ts4_init_state_8864A920, run fn_8864A770, reset 0x8864A5E8 (this file), teardown 0x8864A8A8.
 * Plain route (/Oc). The vectors are cleared with an inline erase(first, last), which is why the
 * copy loops count (last - last) elements. */
#include "vx1_vector.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

extern "C" void ts4_if_call_seq_u32_off28_88648740(void *p);
extern "C" unsigned int ts4_if_get_u32_off0_88644920(void *p);

struct Q5sWorkerRec1C { unsigned int w[7]; };
struct Q5sWorkerRec14 { unsigned int w[5]; };

/* begin/end/capacity vector; erase(f, l) copies [l, end) down to f and moves end. */
template <class T> struct Q5sWorkerVec {
    T *first;
    T *last;
    T *cap;
    __forceinline T *erase(T *f, T *l)
    {
        T *d = f;
        for (int n = (int)(last - l); n > 0; --n) {
            *d = *l;
            ++l;
            ++d;
        }
        last = d;
        return f;
    }
    __forceinline void clear() { erase(first, last); }
};

struct Q5sAnimWorker {
    Q5sWorkerVec<Q5sWorkerRec1C> recs;   /* +0x00 */
    Q5sWorkerVec<Q5sWorkerRec14> items;  /* +0x0C */
    char pad_0018[0x10];
    Q5sWorkerVec<__vector4> va;          /* +0x28 */
    Q5sWorkerVec<__vector4> vb;          /* +0x34 */
    Q5sWorkerVec<__vector4> vc;          /* +0x40 */
    char pad_004c[0x24];
    char sub70[0x30];                    /* +0x70 */
    char suba0[0x8];                     /* +0xA0 */
    unsigned int fa8;                    /* +0xA8 */
    unsigned int fac;                    /* +0xAC */
    void Reset();
};

/* 0x8864A5E8: clear the three vector4 lists, reset the sub-objects at +0x70 and +0xA0, clear the two
 * record lists and zero the counters at +0xA8/+0xAC. */
void Q5sAnimWorker::Reset()
{
    fac = 0;
    vc.clear();
    va.clear();
    vb.clear();
    ts4_if_call_seq_u32_off28_88648740(sub70);
    ts4_if_get_u32_off0_88644920(suba0);
    fa8 = 0;
    recs.clear();
    items.clear();
}
