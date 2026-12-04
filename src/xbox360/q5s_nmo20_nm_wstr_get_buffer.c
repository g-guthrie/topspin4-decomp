/* fn_8819C528 @ 0x8819C528 (/Oc, LTCG route).
 * ATL CSimpleStringT<wchar_t>::GetBuffer(n) with PrepareWrite/PrepareWrite2/Reallocate inlined.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned short u16;
typedef struct Q5sNmo20WsStr { u16 *data; } Q5sNmo20WsStr;
struct Q5sNmo20WsHdr;
typedef struct Q5sNmo20WsMgr Q5sNmo20WsMgr;
typedef struct Q5sNmo20WsMgrVt {
    void *f0;
    void *f4;
    void *f8;
    struct Q5sNmo20WsHdr *(*realloc)(Q5sNmo20WsMgr *m, struct Q5sNmo20WsHdr *h, int n, int elem);
} Q5sNmo20WsMgrVt;
struct Q5sNmo20WsMgr { const Q5sNmo20WsMgrVt *vt; };
typedef struct Q5sNmo20WsHdr { Q5sNmo20WsMgr *mgr; int len; int cap; int refs; } Q5sNmo20WsHdr;
#define Q5S_NMO20_WS_HDR(d) ((Q5sNmo20WsHdr *)(d) - 1)
extern void ts4_wstr_fork_8819C460(Q5sNmo20WsStr *s, int n);
static __forceinline void q5s_nmo20_ws_realloc(Q5sNmo20WsStr *s, int n)
{
    Q5sNmo20WsHdr *h = Q5S_NMO20_WS_HDR(s->data);
    Q5sNmo20WsHdr *nh = h->mgr->vt->realloc(h->mgr, h, n, 2);
    s->data = (u16 *)(nh + 1);
}
static __forceinline void q5s_nmo20_ws_prepare2(Q5sNmo20WsStr *s, int n)
{
    Q5sNmo20WsHdr *h = Q5S_NMO20_WS_HDR(s->data);
    if (h->len > n)
        n = h->len;
    if (h->refs > 1) {
        ts4_wstr_fork_8819C460(s, n);
    } else if (h->cap < n) {
        int nn = h->cap;
        if (nn > 1024)
            nn += 1024;
        else
            nn *= 2;
        if (nn < n)
            nn = n;
        q5s_nmo20_ws_realloc(s, nn);
    }
}
u16 *fn_8819C528(Q5sNmo20WsStr *s, int n)
{
    Q5sNmo20WsHdr *h = Q5S_NMO20_WS_HDR(s->data);
    int shared = 1 - h->refs;
    int tooshort = h->cap - n;
    if ((shared | tooshort) < 0)
        q5s_nmo20_ws_prepare2(s, n);
    return s->data;
}
