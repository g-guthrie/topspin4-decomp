/* Shot subsystem: ball-link cursor checks (round 7, LTCG, /Oc).
 * The cursor {index, link, t, id} walks the per-sample items of a ball link (Ts4BallLink +0x7C, 8-byte items)
 * in step with the link's ball prediction samples (Ts4BallPrediction +0x5A0, 0x30-byte samples). */
#include "include/ts4/ts4.h"

struct Q5sR7Item8 { int a, b; };

struct Q5sR7Cursor {
    int index;                    /* +0x0 */
    Ts4BallLink *link;            /* +0x4 */
    float t;                      /* +0x8 */
    int prediction_id;            /* +0xC */
    bool link_complete();
};

extern "C" unsigned char ts4_cursor_out_of_range_886603C0(Q5sR7Cursor *c);

/* std::vector begin/end view over a pair of shared-type fields; size() as a member gives the original's
 * register order (a free template helper is 9 instructions off). */
template <class T> struct Q5sR7Span {
    T *first;
    T *last;
    int size() const { return last - first; }
};
#define Q5S_R7_SPAN(T, field) (*(Q5sR7Span<T> *)&(field))

/* Swing_DLL.xex 0x88660520: false when the cursor is out of range, when its link has no prediction or a
 * prediction with another id; otherwise whether the link holds one item per predicted ball sample. */
bool Q5sR7Cursor::link_complete()
{
    if (ts4_cursor_out_of_range_886603C0(this))
        return false;
    if (!link->prediction)
        return false;
    if (link->prediction_id != prediction_id)
        return false;
    return Q5S_R7_SPAN(Ts4BallSample, link->prediction->samples_begin).size() ==
           Q5S_R7_SPAN(Q5sR7Item8, link->items_begin).size();
}
