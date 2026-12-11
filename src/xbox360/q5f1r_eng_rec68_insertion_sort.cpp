/* q5f1r_eng: 0x88270C60. std::_Insertion_sort for 0x68-byte records keyed by the float at +0x2C (ascending).
 * A new minimum is rotated to the front with copy_backward; anything else goes through the unguarded insert. */
struct Ts4Rec68 {
    char pad_000[0x2c];
    float key;                                   /* +0x2C sort key */
    char pad_030[0x38];
};

extern "C" void ts4_get_u32_off18_88271478(Ts4Rec68 *dst, const Ts4Rec68 *src);
extern "C" Ts4Rec68 *ts4_rec68_copy_backward_88271970(const Ts4Rec68 *first, const Ts4Rec68 *last, Ts4Rec68 *dst);
extern "C" void ts4_rec68_unguarded_insert_88271600(Ts4Rec68 *last, Ts4Rec68 val);

static inline bool rec68_less(const Ts4Rec68 &a, const Ts4Rec68 &b) { return a.key < b.key; }

extern "C" void ts4_rec68_insertion_sort_88270C60(Ts4Rec68 *first, Ts4Rec68 *last)
{
    if (first != last) {
        for (Ts4Rec68 *next = first + 1; next != last; ++next) {
            Ts4Rec68 val = *next;
            if (rec68_less(val, *first)) {
                ts4_rec68_copy_backward_88271970(first, next, next + 1);
                ts4_get_u32_off18_88271478(first, &val);
            } else {
                ts4_rec68_unguarded_insert_88271600(next, val);
            }
        }
    }
}
