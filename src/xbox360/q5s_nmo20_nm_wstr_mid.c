#include "host_compat.h"
/* ts4_wstr_mid_8819C828 @ 0x8819C828 (/Oc, LTCG route).
 * ATL CStringT<wchar_t>::Mid(first, count): whole-string case shares the data (AddRef via 8819C5F0).
 */
typedef unsigned short u16;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo20WsStr { u16 *data; } Q5sNmo20WsStr;
#define Q5S_NMO20_WS_LEN(d) (*(int *)((char *)(d) - 0xC))
extern u16 *fn_8819C528(Q5sNmo20WsStr *s, int n);
TS4_UNUSED_HELPER static __inline void q5s_nmo20_ws_setlen(Q5sNmo20WsStr *s, int n)
{
    Q5S_NMO20_WS_LEN(s->data) = n;
    { u16 *d; u16 **pd = &d; *pd = s->data; d[n] = 0; }
}
typedef struct Q5sNmo20WsAlloc Q5sNmo20WsAlloc;
typedef struct Q5sNmo20WsHdr { Q5sNmo20WsAlloc *alloc; int len; int cap; int refs; } Q5sNmo20WsHdr;
extern Q5sNmo20WsHdr *ts4_if_get_u32_offc_8819C5F0(Q5sNmo20WsHdr *h);
extern Q5sNmo20WsStr *fn_8819C128(Q5sNmo20WsStr *s, const u16 *src, int len, Q5sNmo20WsAlloc *a);
Q5sNmo20WsStr *ts4_wstr_mid_8819C828(Q5sNmo20WsStr *out, const Q5sNmo20WsStr *s, int first, int count)
{
    int len;
    if (first < 0) first = 0;
    if (count < 0) count = 0;
    len = Q5S_NMO20_WS_LEN(s->data);
    if (first + count > len) count = len - first;
    if (first > len) count = 0;
    if (first == 0 && count == len)
        out->data = (u16 *)((char *)ts4_if_get_u32_offc_8819C5F0((Q5sNmo20WsHdr *)s->data - 1) + 0x10);
    else
        fn_8819C128(out, s->data + first, count, ((Q5sNmo20WsHdr *)s->data - 1)->alloc);
    return out;
}
