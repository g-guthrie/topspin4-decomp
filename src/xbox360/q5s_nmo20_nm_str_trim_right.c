/* fn_8819BCC0 @ 0x8819BCC0 (/Oc, LTCG route).
 * ATL CStringT<char>::TrimRight(targets): scan with strchr, then Truncate (GetBuffer + SetLength). The scan pointer is unsigned char so the loop test stays lbz/cmplwi.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo20NdStr { char *data; } Q5sNmo20NdStr;
typedef struct Q5sNmo20NdHdr { void *mgr; int len; int cap; int refs; } Q5sNmo20NdHdr;
#define Q5S_NMO20_ND_HDR(d) ((Q5sNmo20NdHdr *)(d) - 1)
#define Q5S_NMO20_ND_LEN(d) (Q5S_NMO20_ND_HDR(d)->len)
extern void ts4_string_fork_8819B530(Q5sNmo20NdStr *s, int n);
extern char *ts4_string_get_buffer_8819B5F8(Q5sNmo20NdStr *s, int n);
static __inline void q5s_nmo20_nd_setlen(Q5sNmo20NdStr *s, int n)
{
    Q5S_NMO20_ND_LEN(s->data) = n;
    s->data[n] = 0;
}
extern char *fn_88563500(const char *s, int c);
Q5sNmo20NdStr *fn_8819BCC0(Q5sNmo20NdStr *s, const char *targets)
{
    const unsigned char *p;
    const char *last;
    if (targets == 0 || *targets == 0)
        return s;
    p = (const unsigned char *)s->data;
    last = 0;
    while (*p != 0) {
        if (fn_88563500(targets, (char)*p) != 0) {
            if (last == 0)
                last = (const char *)p;
        } else {
            last = 0;
        }
        p++;
    }
    if (last != 0) {
        int n = (int)(last - s->data);
        ts4_string_get_buffer_8819B5F8(s, n);
        q5s_nmo20_nd_setlen(s, n);
    }
    return s;
}
