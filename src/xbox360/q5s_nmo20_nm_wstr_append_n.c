/* ts4_wstr_append_n_8819C210 @ 0x8819C210 (/Oc, LTCG route).
 * ATL CSimpleStringT<wchar_t>::Append(psz, n), handling a source that aliases the buffer.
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
void ts4_wstr_append_n_8819C210(Q5sNmo20WsStr *s, const u16 *src, int n)
{
    unsigned int off = src - s->data;
    unsigned int len = Q5S_NMO20_WS_LEN(s->data);
    int total = len + n;
    u16 *d = fn_8819C528(s, total);
    if (off <= len)
        src = d + off;
    memcpy(d + len, src, n * 2);
    q5s_nmo20_ws_setlen(s, total);
}
