typedef unsigned int u32;
typedef struct Ts4OffsetSpan12 {
    int data_offset;
    int count;
    u32 capacity;
    u32 metadata[3];
} Ts4OffsetSpan12;
void ts4_copy_offset_span12(Ts4OffsetSpan12 *destination, const Ts4OffsetSpan12 *source);

typedef struct Ts4SpanArray {
    int data_offset;
    int count;
    u32 capacity;
    u32 word0c;
    unsigned char b10, b11, b12, b13, b14, b15, b16;
} Ts4SpanArray;

/* 0x88171E58: assign a self-relative array of offset spans (stride 0x18). Copies each source element over
 * the destination element at the same position while the index is below the destination's count, then
 * raises the count to the source count, and copies the trailing word and 7 flag bytes.
 * Codegen: the destination address must be written as dst_base + (p - src_base) (target keeps the
 * delta in r25), and "for (p = s; e != p; ...)" gives the li/mr order and the cmplw operand order. */
void ts4_copy_span_array_88171E58(Ts4SpanArray *dst, const Ts4SpanArray *src)
{
    int count = src->count;
    if (count > 0 && dst->data_offset != -1 && src->data_offset != -1 && dst->capacity >= (u32)count) {
        char *db = (char *)dst + dst->data_offset;
        const Ts4OffsetSpan12 *s = (const Ts4OffsetSpan12 *)((const char *)src + src->data_offset);
        const Ts4OffsetSpan12 *e = s + count;
        const Ts4OffsetSpan12 *p;
        u32 i = 0;
        for (p = s; e != p; ++p, ++i) {
            if ((u32)dst->count > i)
                ts4_copy_offset_span12((Ts4OffsetSpan12 *)(db + ((const char *)p - (const char *)s)), p);
        }
        {
            u32 n = dst->count;
            if (n < (u32)count)
                n = count;
            dst->count = n;
        }
    }
    dst->word0c = src->word0c;
    dst->b10 = src->b10;
    dst->b11 = src->b11;
    dst->b12 = src->b12;
    dst->b13 = src->b13;
    dst->b14 = src->b14;
    dst->b15 = src->b15;
    dst->b16 = src->b16;
}
