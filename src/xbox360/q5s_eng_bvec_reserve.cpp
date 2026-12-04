/* Engine: byte vector {first, last, end} reserve(n). When capacity is short,
 * allocate n bytes through the allocator stored at +8, copy the old bytes,
 * free the old block and re-seat first/last/end. Notes for matching: size is
 * read from the members before the first/last locals; the copy uses
 * dest + (it - first) so the trip count is recomputed; the new block is
 * assigned back into the `first` local so it coalesces with r31. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define TS4_SIZE_T unsigned int
#else
#define TS4_SIZE_T __SIZE_TYPE__
#endif
inline void *operator new(TS4_SIZE_T, void *p) { return p; }
extern "C" void *ts4_if_call_seq_u32_lbl_88D45B38_88150878(void *alloc, u32 n);
extern "C" void ts4_destroy_owned_object(void *);
struct Ts4BVec { u8 *first; u8 *last; u8 *end; };
static inline void bvec_ucopy(u8 *first, u8 *last, u8 *dest) { for (u8 *it = first; it != last; ++it) new (dest + (it - first)) u8(*it); }
extern "C" void ts4_bvec_reserve_88264208(Ts4BVec *v, u32 n)
{
    if ((u32)(v->end - v->first) < n) {
        u32 size = v->last - v->first;
        u8 *first = v->first;
        u8 *last = v->last;
        if (v->first) {
            u8 *buf = n ? (u8 *)ts4_if_call_seq_u32_lbl_88D45B38_88150878(&v->end, n) : 0;
            bvec_ucopy(first, last, buf);
            first = buf;
            ts4_destroy_owned_object(v->first);
        } else {
            first = n ? (u8 *)ts4_if_call_seq_u32_lbl_88D45B38_88150878(&v->end, n) : 0;
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
