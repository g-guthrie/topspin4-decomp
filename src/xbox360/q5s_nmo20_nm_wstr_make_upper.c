/* ts4_wstr_make_upper_8819C7B8 @ 0x8819C7B8 (/Oc, LTCG route).
 * ATL CStringT<wchar_t>::MakeUpper: towupper over the buffer.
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
    { u16 *d; u16 **pd = &d; *pd = s->data; d[n] = 0; }
}
extern u16 ts4_if_fn_885677C0(u16 c);
Q5sNmo20WsStr *ts4_wstr_make_upper_8819C7B8(Q5sNmo20WsStr *s)
{
    int n = Q5S_NMO20_WS_LEN(s->data);
    u16 *p = fn_8819C528(s, n);
    while (*p) {
        *p = ts4_if_fn_885677C0(*p);
        p++;
    }
    q5s_nmo20_ws_setlen(s, n);
    return s;
}
