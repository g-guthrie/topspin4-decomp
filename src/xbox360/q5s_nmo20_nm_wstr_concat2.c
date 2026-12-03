/* fn_8819C3F0 @ 0x8819C3F0 (/Oc, LTCG route).
 * ATL CStringT<wchar_t>::Concatenate-style: GetBuffer(alen+blen), copy both parts, SetLength.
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
void fn_8819C3F0(Q5sNmo20WsStr *s, const u16 *a, int alen, const u16 *b, int blen)
{
    int n = alen + blen;
    u16 *d = fn_8819C528(s, n);
    memcpy(d, a, alen * 2);
    memcpy(d + alen, b, blen * 2);
    q5s_nmo20_ws_setlen(s, n);
}
