/* std::sort helper for 0x44-byte records ordered by descending int key at +0x20:
 * unguarded insertion sort (each element linear-inserted without a bounds check) (cont, r8). */
typedef unsigned char u8;
struct ContRec44 {
    int w00, w04, w08, w0c, w10, w14, w18, w1c;
    int key;      /* +0x20 */
    int w24, w28;
    u8 b2c, b2d, b2e, b2f;
    int w30, w34, w38, w3c, w40;
    ContRec44 &operator=(const ContRec44 &o)
    {
        w00 = o.w00; w04 = o.w04; w08 = o.w08; w0c = o.w0c; w10 = o.w10; w14 = o.w14; w18 = o.w18; w1c = o.w1c;
        key = o.key; w24 = o.w24; w28 = o.w28;
        b2c = o.b2c; b2d = o.b2d; b2e = o.b2e; b2f = o.b2f;
        w30 = o.w30; w34 = o.w34; w38 = o.w38; w3c = o.w3c; w40 = o.w40;
        return *this;
    }
};

static inline bool rec44_greater(const ContRec44 &a, const ContRec44 &b) { return a.key > b.key; }

static inline void unguarded_linear_insert(ContRec44 *last, ContRec44 val)
{
    ContRec44 *next = last - 1;
    while (rec44_greater(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}

/* 0x88186908 */
extern "C" void ts4_rec44_unguarded_insertion_sort_88186908(ContRec44 *first, ContRec44 *last)
{
    for (ContRec44 *i = first; i != last; ++i)
        unguarded_linear_insert(i, *i);
}
