/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): std::sort helpers for 0x68-byte records keyed by the float at +0x2C
 * (eng subsystem, Q5S round 3). Elements are copied with ts4_get_u32_off18_88271478 (record assignment).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c only. Spec: work/specs/Q5S/q5s_eng_sort68.json.
 *
 * The key is hoisted into a float local and compared through bool inline helpers: that gives the target's
 * materialised compare (li 1 / blt / li 0 / clrlwi / cmplwi). With the callee's own LTCG body as context
 * (fk_004.c) the compiler sees that the callee keeps r4 and the code no longer matches.
 */
struct Ts4Rec68 {
    char pad_000[0x2c];
    float key;                                   /* +0x2C sort key */
    char pad_030[0x38];
};

extern "C" void ts4_get_u32_off18_88271478(Ts4Rec68 *dst, const Ts4Rec68 *src);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

static inline bool rec68_less_key(const Ts4Rec68 &a, float b) { return a.key < b; }
static inline bool rec68_key_less(float a, const Ts4Rec68 &b) { return a < b.key; }

/* Swing_DLL.xex 0x88271600: unguarded linear insert (std::_Unguarded_insert style). */
extern "C" void ts4_rec68_unguarded_insert_88271600(Ts4Rec68 *last, Ts4Rec68 val)
{
    float key = val.key;
    Ts4Rec68 *next = last - 1;
    while (rec68_key_less(key, *next)) {
        ts4_get_u32_off18_88271478(last, next);
        last = next;
        --next;
    }
    ts4_get_u32_off18_88271478(last, &val);
}

/* Swing_DLL.xex 0x88270B80: unguarded partition around a pivot passed by value. */
extern "C" Ts4Rec68 *ts4_rec68_unguarded_partition_88270B80(Ts4Rec68 *first, Ts4Rec68 *last, Ts4Rec68 pivot)
{
    float key = pivot.key;
    for (;;) {
        while (rec68_less_key(*first, key))
            ++first;
        do
            --last;
        while (rec68_key_less(key, *last));
        if (!(first < last))
            return first;
        Ts4Rec68 tmp;
        memcpy(&tmp, first, sizeof tmp);
        ts4_get_u32_off18_88271478(first, last);
        ts4_get_u32_off18_88271478(last, &tmp);
        ++first;
    }
}
