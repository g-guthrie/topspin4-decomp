/* nearmiss: 1 off (LTCG /Oc); add r10, r10, r11 where the target has add r10, r11, r10 (commutative operand
 * order of begin + min(n, size - pos)). Tried: 11 spellings of last (reassociations, b local, ref m, int m,
 * += split, &first[pos]) and perm_auto --targeted (53 candidates, no gain). Blocker: operand-order tool
 * limit (tools/operand_order_pad.py is fn_check only); odds improve when it supports LTCG. */
#include "include/ts4/ts4.h"
extern "C" const char lbl_880D19E0[];
extern "C" void *fn_88562EF8(const char *msg);
extern "C" void fn_88562E80(void *error);
extern "C" void *fn_88562DC0(void *dst, const void *src, unsigned int n);
extern "C" void ts4_if_call_seq_lbl_880D19E0_88155A40(Ts4Text *t, unsigned int n);

static __inline const unsigned int &tx_min(const unsigned int &a, const unsigned int &b) { return b < a ? b : a; }
static __inline unsigned int tx_size(const Ts4Text *t) { return (unsigned int)(t->last - t->first); }
static __inline char *tx_copy(const char *first, const char *last, char *dest)
{
    unsigned int n;
    if (last == first)
        return dest;
    n = (unsigned int)(last - first);
    return (char *)fn_88562DC0(dest, first, n) + n;
}

/* 0x881608E8: string(const string &src, pos, n): throws out_of_range when pos > src.size(),
 * then builds a copy of the min(n, size() - pos) characters at pos. */
extern "C" Ts4Text *ts4_text_construct_substr_881608E8(Ts4Text *t, const Ts4Text *src, unsigned int pos, unsigned int n)
{
    if (pos > tx_size(src))
        fn_88562E80(fn_88562EF8(lbl_880D19E0));
    {
        unsigned int m = tx_min(n, tx_size(src) - pos);
        const char *first = src->first + pos;
        const char *last = src->first + pos + m;
        char **end_slot = &t->end;
        t->first = 0;
        t->last = 0;
        *end_slot = 0;
        ts4_if_call_seq_lbl_880D19E0_88155A40(t, (unsigned int)(last - first) + 1);
        t->last = tx_copy(first, last, t->first);
        *t->last = 0;
    }
    return t;
}
