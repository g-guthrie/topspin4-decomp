/* nearmiss: 49 off (size 0xc4 vs 0x104); concrete blocker: the target contains two back-to-back copies of the
 * first-char find loop in the multi-char path (loop A at +0x4C reloads *f2, its hit jumps into loop B at +0x7C
 * which retests the same element), i.e. the original source spells the find twice (likely an inlined
 * std::find called from a Dinkumware search helper whose shape is not yet known). perm_auto (162 candidates)
 * best 43. Odds improve once another Dinkumware search/find_first_of instance in this binary is matched
 * and gives the exact helper source. */
const char *ts4_char_search_88168F08(const char *f1, const char *l1, const char *f2, const char *l2)
{
    const char *m2;
    if (f1 == l1 || f2 == l2)
        return f1;
    m2 = f2 + 1;
    if (m2 == l2) {
        for (; f1 != l1; ++f1)
            if (*f1 == *f2)
                break;
        return f1;
    }
    for (;;) {
        const char *m1;
        const char *p2;
        for (; f1 != l1; ++f1)
            if (*f1 == *f2)
                break;
        if (f1 == l1)
            return l1;
        m1 = f1 + 1;
        p2 = m2;
        for (;;) {
            if (m1 == l1)
                return l1;
            if (*m1 != *p2)
                break;
            if (++p2 == l2)
                return f1;
            ++m1;
        }
        ++f1;
    }
}
