/* ts4_wstr_delete_char_8819C698 @ 0x8819C698 (/Oc, LTCG route).
 * ATL CStringT<wchar_t>::Delete(index, 1); Delete body force-inlined.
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
static __inline void q5s_nmo20_ws_setlen(Q5sNmo20WsStr *s, int n)
{
    Q5S_NMO20_WS_LEN(s->data) = n;
    s->data[n] = 0;
}
typedef struct Q5sNmo20WsHdr { void *mgr; int len; int cap; int refs; } Q5sNmo20WsHdr;
extern void ts4_wstr_fork_8819C460(Q5sNmo20WsStr *s, int n);
extern void fn_88562DC0(void *dst, const void *src, unsigned int n);
#define Q5S_NMO20_WS_HDR(d) ((Q5sNmo20WsHdr *)(d) - 1)
static __inline u16 *q5s_nmo20_ws_getbuf(Q5sNmo20WsStr *s)
{
    Q5sNmo20WsHdr *h = Q5S_NMO20_WS_HDR(s->data);
    if (h->refs > 1)
        ts4_wstr_fork_8819C460(s, h->len);
    return s->data;
}
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline int q5s_nmo20_ws_delete(Q5sNmo20WsStr *s, int index, int count)
{
    int len;
    if (index < 0) index = 0;
    if (count < 0) count = 0;
    len = Q5S_NMO20_WS_LEN(s->data);
    if (count + index > len)
        count = len - index;
    if (count > 0) {
        int nlen = len - count;
        int ncopy = len - (index + count) + 1;
        u16 *buf = q5s_nmo20_ws_getbuf(s);
        fn_88562DC0(buf + index, buf + index + count, ncopy * 2);
        q5s_nmo20_ws_setlen(s, nlen);
    }
    return Q5S_NMO20_WS_LEN(s->data);
}
int ts4_wstr_delete_char_8819C698(Q5sNmo20WsStr *s, int index)
{
    return q5s_nmo20_ws_delete(s, index, 1);
}
