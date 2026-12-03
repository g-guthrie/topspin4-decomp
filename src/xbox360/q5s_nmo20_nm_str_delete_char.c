/* ts4_string_delete_char_8819B768 @ 0x8819B768 (/Oc, LTCG route).
 * ATL CStringT<char>::Delete(index, 1); Delete body force-inlined.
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
extern void fn_88562DC0(void *dst, const void *src, unsigned int n);
static __inline char *q5s_nmo20_nd_getbuf(Q5sNmo20NdStr *s)
{
    Q5sNmo20NdHdr *h = Q5S_NMO20_ND_HDR(s->data);
    if (h->refs > 1)
        ts4_string_fork_8819B530(s, h->len);
    return s->data;
}
static __forceinline int q5s_nmo20_nd_delete(Q5sNmo20NdStr *s, int index, int count)
{
    int len;
    if (index < 0) index = 0;
    if (count < 0) count = 0;
    len = Q5S_NMO20_ND_LEN(s->data);
    if (count + index > len)
        count = len - index;
    if (count > 0) {
        int nlen = len - count;
        int ncopy = len - (index + count) + 1;
        char *buf = q5s_nmo20_nd_getbuf(s);
        fn_88562DC0(buf + index, buf + index + count, ncopy);
        q5s_nmo20_nd_setlen(s, nlen);
    }
    return Q5S_NMO20_ND_LEN(s->data);
}
int ts4_string_delete_char_8819B768(Q5sNmo20NdStr *s, int index)
{
    return q5s_nmo20_nd_delete(s, index, 1);
}
