/* nearmiss: ~46 off; concrete blocker: SGI std::search over u16; the target keeps first1 in r3, does no re-check after the inlined find (not-found path is mr r3,r4) and loads *p first in the inner compare; no while/for find shape reproduces it. perm_auto (168 candidates, 300 s) best 53 vs baseline 57. Check: ts4_u16_search_881AC348=0x881ac348, context pp1_pool_primer.c. */
/* Swing_DLL.xex 0x881AC348: std::search over unsigned short ranges (SGI STL): first occurrence of
   [first2, last2) in [first1, last1); returns first1 for an empty range, last1 when absent. */
typedef unsigned short u16;

static __inline const u16 *eng_find_u16(const u16 *first, const u16 *last, const u16 *val)
{
    while (first != last && *first != *val)
        ++first;
    return first;
}

const u16 *ts4_u16_search_881AC348(const u16 *first1, const u16 *last1, const u16 *first2, const u16 *last2)
{
    const u16 *tmp;
    const u16 *p1;
    const u16 *p;
    const u16 *current;
    if (first1 == last1 || first2 == last2)
        return first1;
    tmp = first2;
    ++tmp;
    if (tmp == last2)
        return eng_find_u16(first1, last1, first2);
    p1 = first2;
    ++p1;
    current = first1;
    while (first1 != last1) {
        first1 = eng_find_u16(first1, last1, first2);
        if (first1 == last1)
            return last1;
        p = p1;
        current = first1;
        if (++current == last1)
            return last1;
        while (*current == *p) {
            if (++p == last2)
                return first1;
            if (++current == last1)
                return last1;
        }
        ++first1;
    }
    return first1;
}
