/* nmo 2026-12-02: f (0x88701050) down to 1 off (/Oc) by copying DATA through an address-taken local (`static __inline char *q5_dp_v(char *x){char *v; char **pv=&v; *pv=x; return v;}` then `memcpy(q5_dp_v((S)->DATA) + (S)->SIZE, ...)`): registers now match (lwz r11 data / lwz r10 size) but the add is still `add r3,r10,r11` (target r11,r10). Same 1 off for: size address-taken as well, either operand order, &d[size], at(d,o) inlines with o or d address-taken, d/z locals in either order, plus n address-taken in the grow test or the final +=. Size-only or n-only address-taken: 3 off. g (0x88700F88) gets worse (6-8) with all of these. */
/* nearmiss: 0x88701050 3 off (f), 0x88700F88 5 off (g) (LTCG /Oc and plain /Oc give the same); byte-buffer
 * appends of a render stream (grow in 0x400 steps, copy, free). Blocker: commutative add operand order only.
 * f: target `add r3,data,size` (lower offset first), ours size,data. g: target `add r11,n,size` (parameter
 * before load) at the three size+n sites and frame 0x80 (ours 0x90). C++ members, inline pointer helpers
 * (flips only the final `size += n`), casts, compare spellings and operand_order_pad 0-9 do not flip them. */
typedef unsigned int u32;
typedef struct Ts4RendStream {
    char pad_0000[0xC];
    char *rec_data; u32 rec_size; u32 rec_capacity;
    char *byte_data; u32 byte_size; u32 byte_capacity;
} Ts4RendStream;
typedef struct Ts4RendDisplayTag { char pad_0000[0x15680]; int heap_flags; } Ts4RendDisplayTag;
extern Ts4RendDisplayTag *lbl_88D45AD4;
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
extern void ts4_registry_dispatch_888860A0(void *p);
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
static __inline int ts4_rend_display_heap_flags(void)
{
    Ts4RendDisplayTag *d = lbl_88D45AD4;
    int flags = 0;
    if (d) flags = d->heap_flags;
    return flags;
}
#define TS4_REND_STREAM_APPEND(S, DATA, SIZE, CAP, SRC, N) \
    { \
        u32 old = (S)->CAP; \
        if ((S)->SIZE + (N) > old) { \
            char *p; \
            u32 cap; \
            while ((S)->SIZE + (N) > (S)->CAP) { \
                cap = (S)->CAP + 0x400; \
                (S)->CAP = cap; \
            } \
            p = (char *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, cap, 1, ts4_rend_display_heap_flags(), 2); \
            memcpy(p, (S)->DATA, old); \
            ts4_registry_dispatch_888860A0((S)->DATA); \
            (S)->DATA = p; \
        } \
        memcpy((S)->DATA + (S)->SIZE, (SRC), (N)); \
        (S)->SIZE += (N); \
    }
void f(Ts4RendStream *s, const void *rec)
{
    TS4_REND_STREAM_APPEND(s, rec_data, rec_size, rec_capacity, rec, 0x34)
}
void g(Ts4RendStream *s, const void *src, u32 n)
{
    TS4_REND_STREAM_APPEND(s, byte_data, byte_size, byte_capacity, src, n)
}
