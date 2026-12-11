/* Swing_DLL.xex 0x881608E8: string(const string &src, pos, n) (STLport-style substring constructor).
 * Throws out_of_range when pos > src.size(), then range-initialises from the min(n, size() - pos)
 * characters at pos: allocate n + 1, copy, terminate.
 * LTCG /Oc. The add `begin + m` takes begin first only with the STLport-style tag/value temporaries at the
 * call sites (allocator, iterator tags, __true_type, char()): call-site temporaries count as function locals
 * for the operand-order rule (matching-tips OP1 period 8; five dead pads gave the same code). */
#include "include/ts4/ts4.h"
extern "C" const char lbl_880D19E0[];
extern "C" void *fn_88562EF8(const char *msg);
extern "C" void fn_88562E80(void *error);
extern "C" void *fn_88562DC0(void *dst, const void *src, unsigned int n);
extern "C" void ts4_if_call_seq_lbl_880D19E0_88155A40(Ts4Text *t, unsigned int n);

struct tx_true_type {};
struct tx_forward_iterator_tag {};
struct tx_random_access_iterator_tag {};
struct tx_allocator {};

static __inline const unsigned int &tx_min(const unsigned int &a, const unsigned int &b) { return b < a ? b : a; }
static __inline unsigned int tx_size(const Ts4Text *t) { return (unsigned int)(t->last - t->first); }
static __inline int tx_distance(const char *first, const char *last, const tx_random_access_iterator_tag &)
{
    return (int)(last - first);
}
static __inline char *tx_ucopy(const char *first, const char *last, char *dest, const tx_true_type &,
                                const tx_random_access_iterator_tag &)
{
    unsigned int n;
    if (last == first)
        return dest;
    n = (unsigned int)(last - first);
    return (char *)fn_88562DC0(dest, first, n) + n;
}
static __inline void tx_construct(char *p, const char &value) { *p = value; }
static __inline void tx_base_init(Ts4Text *t, const tx_allocator &)
{
    char **end_slot = &t->end;
    t->first = 0;
    t->last = 0;
    *end_slot = 0;
}
extern "C" Ts4Text *ts4_text_construct_substr_881608E8(Ts4Text *t, const Ts4Text *src, unsigned int pos, unsigned int n)
{
    if (pos > tx_size(src))
        fn_88562E80(fn_88562EF8(lbl_880D19E0));
    {
        unsigned int m = tx_min(n, tx_size(src) - pos);
        const char *first = src->first + pos;
        const char *last = src->first + pos + m;
        tx_base_init(t, tx_allocator());
        {
            int len = tx_distance(first, last, tx_random_access_iterator_tag());
            ts4_if_call_seq_lbl_880D19E0_88155A40(t, (unsigned int)len + 1);
            t->last = tx_ucopy(first, last, t->first, tx_true_type(), tx_random_access_iterator_tag());
            tx_construct(t->last, char());
        }
    }
    return t;
}
