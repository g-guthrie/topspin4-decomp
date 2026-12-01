/* q5s_cont r6: growable text buffer (Ts4Text, basic_string-like) members (LTCG route, /Oc). */
#include "include/ts4/ts4.h"
extern "C" const char lbl_880D19E0[];
extern "C" void *fn_88562EF8(const char *msg);
extern "C" void fn_88562E80(void *error);
extern "C" void *fn_88562DC0(void *dst, const void *src, unsigned int n);

static __inline const unsigned int &tx_min(const unsigned int &a, const unsigned int &b) { return b < a ? b : a; }
static __inline unsigned int tx_size(const Ts4Text *t) { return (unsigned int)(t->last - t->first); }
static __inline char *tx_begin(Ts4Text *t) { return t->first; }
static __inline void tx_move(char *d, const char *s, unsigned int n) { if (n) fn_88562DC0(d, s, n); }
static __inline void tx_erase(Ts4Text *t, char *first, char *last)
{
    if (first != last) {
        tx_move(first, last, (unsigned int)(t->last - last) + 1);
        t->last += first - last;
    }
}

/* 0x88160798: erase(pos, n): throws out_of_range when pos > size(), then removes
 * min(n, size() - pos) characters at pos, moving the tail and its terminator down. */
extern "C" Ts4Text *ts4_text_erase_88160798(Ts4Text *t, unsigned int pos, unsigned int n)
{
    if (pos > tx_size(t))
        fn_88562E80(fn_88562EF8(lbl_880D19E0));
    tx_erase(t, tx_begin(t) + pos, tx_begin(t) + pos + tx_min(n, tx_size(t) - pos));
    return t;
}
