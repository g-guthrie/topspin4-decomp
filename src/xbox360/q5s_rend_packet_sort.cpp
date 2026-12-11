/* Renderer: sort the frame's render-packet pointer array. LTCG route, /Oc. C++: the uninitialised empty
 * comparator object and the by-value begin()/end() temporaries give the target's lbz r5 / mr r4,r3 form. */
#include "include/ts4/render.h"
typedef unsigned int u32;

struct Ts4RendPacketLess { };

extern "C" Ts4RendDisplay *lbl_88D45AD4;
extern "C" void ts4_sort_ptrs_8822A1E8(u32 *first, u32 *last, Ts4RendPacketLess cmp);

/* View of the {begin, end} pair at g_Display+0x1D64 as the vector class it is. */
struct Ts4RendPacketVec {
    u32 *first;
    u32 *last;
    u32 *begin() { return first; }
    u32 *end() { return last; }
    int size() const { return last - first; }
};
static inline Ts4RendPacketVec &ts4_rend_packets(Ts4RendDisplay *d) { return *(Ts4RendPacketVec *)&d->packets_begin; }

/* 0x88703DC8: record the packet count at g_Display+0x1562C, then sort the packet pointers
 * [g_Display+0x1D64, +0x1D68) (same sort as CDisplay::RenderFrame, 0x8875F308). */
extern "C" void ts4_rend_sort_packets_88703DC8(void)
{
    Ts4RendPacketLess less;
    Ts4RendDisplay *d = lbl_88D45AD4;
    d->packet_count = ts4_rend_packets(d).size();
    ts4_sort_ptrs_8822A1E8(ts4_rend_packets(d).begin(), ts4_rend_packets(d).end(), less);
}
