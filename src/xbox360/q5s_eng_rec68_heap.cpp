/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): STLport heap helpers for the 0x68-byte records keyed by the float at +0x2C
 * (same record as q5s_eng_sort68.cpp; elements copied with ts4_get_u32_off18_88271478). Eng subsystem, Q5S round 3.
 * Route: LTCG (/Oc), include ts4_rec68_adjust_heap_88271818, context pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_rec68_heap.json.
 * The empty comparator passed by value after the record is what produces pop_heap's stray byte copy
 * (lbz 0x6f / stb into the outgoing argument slot). push_heap hoists the key into a float local (f31).
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Ts4Rec68 {
    char pad_000[0x2c];
    float key;
    char pad_030[0x38];
};

extern "C" void ts4_get_u32_off18_88271478(Ts4Rec68 *dst, const Ts4Rec68 *src);

static inline bool rec68_less_key(const Ts4Rec68 &a, float b) { return a.key < b; }
struct Ts4Rec68Less { };

static inline bool rec68_less(const Ts4Rec68 &a, const Ts4Rec68 &b) { return a.key < b.key; }

static __forceinline void rec68_push_heap(Ts4Rec68 *first, int hole, int top, Ts4Rec68 value)
{
    float key = value.key;
    int parent = (hole - 1) / 2;
    while (hole > top && rec68_less_key(first[parent], key)) {
        ts4_get_u32_off18_88271478(&first[hole], &first[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    ts4_get_u32_off18_88271478(&first[hole], &value);
}

static __forceinline void rec68_adjust_heap(Ts4Rec68 *first, int hole, int len, Ts4Rec68 value)
{
    int top = hole;
    int second = 2 * hole + 2;
    while (second < len) {
        if (rec68_less(first[second], first[second - 1]))
            second--;
        ts4_get_u32_off18_88271478(&first[hole], &first[second]);
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        ts4_get_u32_off18_88271478(&first[hole], &first[second - 1]);
        hole = second - 1;
    }
    rec68_push_heap(first, hole, top, value);
}


/* Swing_DLL.xex 0x88271818: std::__adjust_heap (comparator passed by value, unused). */
extern "C" void ts4_rec68_adjust_heap_88271818(Ts4Rec68 *first, int hole, int len, Ts4Rec68 value, Ts4Rec68Less)
{
    int top = hole;
    int second = 2 * hole + 2;
    while (second < len) {
        if (rec68_less(first[second], first[second - 1]))
            second--;
        ts4_get_u32_off18_88271478(&first[hole], &first[second]);
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        ts4_get_u32_off18_88271478(&first[hole], &first[second - 1]);
        hole = second - 1;
    }
    rec68_push_heap(first, hole, top, value);
}

/* Swing_DLL.xex 0x88271690: std::make_heap, adjust_heap inlined. */
extern "C" void ts4_rec68_make_heap_88271690(Ts4Rec68 *first, Ts4Rec68 *last)
{
    int len = last - first;
    int parent = (len - 2) / 2;
    for (;;) {
        rec68_adjust_heap(first, parent, len, first[parent]);
        if (parent == 0)
            return;
        parent--;
    }
}

/* Swing_DLL.xex 0x88271568: std::__pop_heap(first, last, result, value, comp). */
extern "C" void ts4_rec68_pop_heap_88271568(Ts4Rec68 *first, Ts4Rec68 *last, Ts4Rec68 *result, Ts4Rec68 value, Ts4Rec68Less comp)
{
    ts4_get_u32_off18_88271478(result, first);
    ts4_rec68_adjust_heap_88271818(first, 0, last - first, value, comp);
}
