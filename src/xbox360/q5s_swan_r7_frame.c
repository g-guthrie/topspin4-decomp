/*
 * Top Spin 4 (Swing_DLL.xex): swing planner frame copy (q5s round 7, subsystem swan).
 * LTCG route (fn_check_ltcg.py, /Oc, pool primer context).
 */
#include "vx1_vector.h"

/* Self-relative array of 16-byte vectors {offset, count, capacity}. */
typedef struct Ts4SwanVecArray {
    int off;                                     /* +0x00 */
    int count;                                   /* +0x04 */
    int cap;                                     /* +0x08 */
} Ts4SwanVecArray;

/* 0x30-byte frame record: self-relative vector array head, then frame data. */
typedef struct Ts4SwanFrame {
    int off;                                     /* +0x00 */
    int count;                                   /* +0x04 */
    char pad_08[0x28];
} Ts4SwanFrame;

typedef struct Ts4SwanFrames {
    int off;                                     /* +0x00 */
    int count;                                   /* +0x04 */
} Ts4SwanFrames;

typedef struct Ts4SwanAnimSrc {
    char pad_000[0x38C];
    Ts4SwanFrames frames;                        /* +0x38C */
} Ts4SwanAnimSrc;

typedef struct Ts4SwanPtrVec {
    int *begin;                                  /* +0x00 */
    int *end;                                    /* +0x04 */
} Ts4SwanPtrVec;

typedef struct Ts4SwanPlanner {
    char pad_00[0x14];
    Ts4SwanAnimSrc *src;                         /* +0x14 */
    char pad_18[0x74];
    Ts4SwanPtrVec layers;                        /* +0x8C */
} Ts4SwanPlanner;

static __inline int ts4_swan_ptrvec_size(const Ts4SwanPtrVec *v) { return v->end - v->begin; }
static __inline Ts4SwanFrame *ts4_swan_frame_at(Ts4SwanFrames *fr, int i)
{
    return (Ts4SwanFrame *)((char *)fr + fr->off) + i;
}

/* 0x886C80C0: copy the frame record min(layer count, frame count) - 1 into out (count clamped to out->cap). */
static __inline int ts4_swan_min_i(int a, int b) { return (b < a) ? b : a; }
void ts4_swan_planner_copy_frame_886C80C0(Ts4SwanPlanner *self, Ts4SwanVecArray *out)
{
    int n = ts4_swan_ptrvec_size(&self->layers);
    if (n > 0) {
        Ts4SwanAnimSrc *s = self->src;
        Ts4SwanFrame *f = ts4_swan_frame_at(&s->frames, ts4_swan_min_i(n - 1, s->frames.count - 1));
        int cnt = f->count;
        int i;
        if (cnt >= out->cap)
            cnt = out->cap;
        out->count = cnt;
        for (i = 0; i < cnt; i++)
            ((__vector4 *)((char *)out + out->off))[i] = ((__vector4 *)((char *)f + f->off))[i];
    }
}
