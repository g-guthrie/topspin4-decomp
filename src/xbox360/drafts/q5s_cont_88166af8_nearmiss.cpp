/* nearmiss: 19 off, all saved-register numbering (target: buf=this+8 r30 > src r29 > end r28 > n r27 > zero r26; ours: src r30 > buf r29, zero r27 > n r26); concrete blocker: regalloc tool limit, perm_auto --targeted 253 candidates (on the forceinline construct() body) found nothing below baseline 19. Shape, stack frame, memcpy temp and branches all match. Check: fn_check_ltcg '??0FixText@@QAA@ABU0@@Z=0x88166af8' --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
extern "C" const char lbl_880D19E0[];
extern "C" void *fn_88562EF8(const char *msg);
extern "C" void fn_88562E80(void *error);
extern "C" void *fn_88562DC0(void *dst, const void *src, unsigned int n);
struct FixAlloc {
    char buf[0x40];
    char *allocate(unsigned int) { return buf; }
};
struct FixVal {
    char *first; char *last; FixAlloc al; char *end;
    FixVal(FixAlloc a) : first(0), last(0), al(a), end(0) {}
};
struct FixText : FixVal {
    FixAlloc get_allocator() const { return al; }
    FixText(const FixText &o);
    void construct(const FixText &o);
};
__forceinline void FixText::construct(const FixText &o)
{
    const char *e = o.last;
    const char *b = o.first;
    unsigned int n = (unsigned int)(e - b);
    unsigned int cap = n + 1;
    if (cap > 0xFFFFFFFFu || cap == 0)
        fn_88562E80(fn_88562EF8(lbl_880D19E0));
    else {
        char *p = al.allocate(cap);
        first = p;
        last = p;
        end = p + cap;
    }
    char *d = first;
    if (e != b)
        d = (char *)fn_88562DC0(d, b, n) + n;
    last = d;
    *d = 0;
}
FixText::FixText(const FixText &o) : FixVal(o.get_allocator()) { construct(o); }
