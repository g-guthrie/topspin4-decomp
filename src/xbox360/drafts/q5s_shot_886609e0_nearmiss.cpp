/* nearmiss: 32 off (size 0x98 vs 0xa8); blocker: the target keeps &prediction->samples (addi 0x5a0), copies begin with
 * clrrwi and reloads begin/end for size() after the i<0 test. Every CSE-blocking form tried (inline accessors re-read per
 * use, C++ span members and an iterator class, cross-module /GL helpers for size/empty/front, address-taken iterator
 * locals, temp stores before the size test) is fully CSEd to 0x98. Odds improve once the real container type of
 * Ts4BallPrediction +0x5A0 (0x30-byte samples, tick at +0x24) is recovered from another matched user of it. */
/* Ball-prediction cursor seek, Swing_DLL.xex 0x886609E0. Check:
 *   fn_check_ltcg.py <this> '?seek@Q5sR7Cursor@@QAAXPAUTs4BallLink@@H@Z=0x886609E0' --flags /Oc
 *     --include '?seek@Q5sR7Cursor@@QAAXPAUTs4BallLink@@H@Z' --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
extern "C" const float g_ts4_event_value;
template <class T> struct Q5sR7Span {
    T *first;
    T *last;
    bool empty() const { return first == last; }
    T &front() { return *first; }
    int size() const { return last - first; }
};
#define Q5S_R7_SPAN(T, field) (*(Q5sR7Span<T> *)&(field))
struct Q5sR7Cursor {
    int index;
    Ts4BallLink *link;
    float t;
    int prediction_id;
    Q5sR7Cursor(Ts4BallLink *l, int i) : index(i), link(l), t(g_ts4_event_value), prediction_id(l->prediction_id) {}
    void seek(Ts4BallLink *l, int frame);
};
void Q5sR7Cursor::seek(Ts4BallLink *l, int frame)
{
    link = l;
    index = 0;
    t = g_ts4_event_value;
    prediction_id = l ? l->prediction_id : 0;
    Q5sR7Span<Ts4BallSample> &v = Q5S_R7_SPAN(Ts4BallSample, l->prediction->samples_begin);
    if (!v.empty()) {
        int i = frame - v.front().tick;
        if (i >= 0 && i < v.size())
            *this = Q5sR7Cursor(l, i);
    }
}
