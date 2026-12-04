/* Swing_DLL.xex 0x8819C128 (size 0x68): wide-string construct from (src, len):
 * allocates len units through the allocator vtable slot 1 (a, len, 2), the data
 * pointer is block + 0x10, stores the length at data - 0xC, terminates and copies.
 * Matching notes (lever BG): the terminator store goes through an address-taken
 * copy of the data pointer (`u16 *d; u16 **pd = &d; *pd = s->data; d[len] = 0;`),
 * which gives the target's index-first `sthx r8,r5,r7`.
 * The fn_ name is kept because cw5_core_c.c refers to it.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo20_nm_wstr_ctor_n.c
 *        fn_8819C128=0x8819C128 --flags /Oc
 */
typedef unsigned short u16;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo20WcAlloc Q5sNmo20WcAlloc;
typedef struct Q5sNmo20WcAllocVt {
    void (*f0)(Q5sNmo20WcAlloc *a);
    char *(*alloc)(Q5sNmo20WcAlloc *a, int n, int elem);
} Q5sNmo20WcAllocVt;
struct Q5sNmo20WcAlloc { const Q5sNmo20WcAllocVt *vt; };
typedef struct Q5sNmo20WcStr { u16 *data; } Q5sNmo20WcStr;
#define Q5S_NMO20_WC_LEN(d) (*(int *)((char *)(d) - 0xC))
Q5sNmo20WcStr *fn_8819C128(Q5sNmo20WcStr *s, const u16 *src, int len, Q5sNmo20WcAlloc *a)
{
    s->data = (u16 *)(a->vt->alloc(a, len, 2) + 0x10);
    Q5S_NMO20_WC_LEN(s->data) = len;
    { u16 *d; u16 **pd = &d; *pd = s->data; d[len] = 0; }
    memcpy(s->data, src, len * 2);
    return s;
}
