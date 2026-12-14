/* Loader_DLL.xex. Four list specializations keep a 12-byte record
   array and a parallel word array. Preserve their separate symbols. */
typedef unsigned long ts4_word;

ts4_word fn_83120558(ts4_word, ts4_word);
ts4_word fn_833E22A0(ts4_word, ts4_word, ts4_word);
ts4_word ts4l_if_call_seq_u32_off0_8310A790(ts4_word, ts4_word);

#ifdef _MSC_VER
#define INLINE __forceinline
#else
#define INLINE inline
#endif

static INLINE ts4_word remove_record(ts4_word base, int index)
{
    ts4_word *records = (ts4_word *)base;
    ts4_word *keys = records + 1;
    ts4_word *count = records + 2;
    ts4_word *capacity = records + 3;
    ts4_word items, tail, resized, remaining;

    if (index < 0 || index >= (int)*count)
        return 0;
    items = *(volatile ts4_word *)records;
    ts4l_if_call_seq_u32_off0_8310A790(items + index * 12, 0);
    remaining = *count;
    if (index != (int)(remaining - 1)) {
        items = *records;
        fn_833E22A0(index * 12 + items, index * 12 + items + 12, (remaining - index) * 12 - 12);
        tail = *keys + index * 4;
        fn_833E22A0(tail, tail + 4, (*count - index) * 4 - 4);
    }
    resized = fn_83120558(*records, (*count - 1) * 12);
    if (resized || (int)*count == 1)
        *records = resized;
    resized = fn_83120558(*keys, (*count - 1) * 4);
    if (resized || (int)*(volatile ts4_word *)count == 1)
        *keys = resized;
    remaining = *(volatile ts4_word *)count - 1;
    *count = remaining;
    *capacity = remaining;
    return 1;
}

ts4_word fn_83119820(ts4_word base, int index)
{
    return remove_record(base, index);
}

ts4_word fn_8311D2F0(ts4_word base, int index)
{
    return remove_record(base, index);
}

ts4_word fn_8311ECC8(ts4_word base, int index)
{
    return remove_record(base, index);
}

ts4_word fn_8313FD78(ts4_word base, int index)
{
    return remove_record(base, index);
}
