/* nearmiss: 60 off (mostly register renumbering from one extra IV); concrete blocker: the target keeps three
 * induction values (source pointer, destination pointer+4 for offset/count/capacity, and a dst-src delta
 * used only for the trailing word0c store via stwx delta,(p+0xC)), so the element copy is an out-of-line
 * helper (span copy + word0c) that LTCG inlined here. That helper (0x10-byte sibling of
 * ts4_copy_offset_span12 0x881720B8) is not identified or matched yet; odds improve once it is and can be
 * put in context. Tried: pointer/delta, index, and mixed forms; perm_auto 132 candidates, no gain.
 * Sister of q5s_cont_r6_span_array_copy.c (0x88171E58, MATCH). */
#ifdef _MSC_VER
#define TS4_FORCEINLINE static __forceinline
#else
#define TS4_FORCEINLINE static inline
#endif
typedef unsigned int u32;
extern void *memcpy(void *destination, const void *source, unsigned long size);

typedef struct Ts4OffsetSpan4 {
    int data_offset;
    int count;
    u32 capacity;
    u32 word0c;
} Ts4OffsetSpan4;

TS4_FORCEINLINE void span4_copy(Ts4OffsetSpan4 *d, const Ts4OffsetSpan4 *s)
{
    int count = s->count;
    if (count > 0 && d->data_offset != -1 && s->data_offset != -1 && d->capacity >= (u32)count) {
        memcpy((char *)d + d->data_offset, (const char *)s + s->data_offset, count * 4);
        {
            u32 n = d->count;
            if (n < (u32)count)
                n = count;
            d->count = n;
        }
    }
    d->word0c = s->word0c;
}

typedef struct Ts4SpanArray16 {
    int data_offset;
    int count;
    u32 capacity;
} Ts4SpanArray16;

void ts4_copy_span4_array_881881C8(Ts4SpanArray16 *dst, const Ts4SpanArray16 *src)
{
    int count = src->count;
    if (count > 0 && dst->data_offset != -1 && src->data_offset != -1 && dst->capacity >= (u32)count) {
        Ts4OffsetSpan4 *d = (Ts4OffsetSpan4 *)((char *)dst + dst->data_offset);
        const Ts4OffsetSpan4 *s = (const Ts4OffsetSpan4 *)((const char *)src + src->data_offset);
        const Ts4OffsetSpan4 *e = s + count;
        const Ts4OffsetSpan4 *p;
        u32 i = 0;
        for (p = s; e != p; ++p, ++i) {
            if ((u32)dst->count > i)
                span4_copy(&d[i], p);
        }
        {
            u32 n = dst->count;
            if (n < (u32)count)
                n = count;
            dst->count = n;
        }
    }
}
