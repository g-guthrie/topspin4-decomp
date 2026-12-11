/* fn_8819B818 @ 0x8819B818 (/Oc, LTCG route).
 * ATL CStringT<char>::Replace(chOld, chNew): copy-on-first-hit via GetBuffer, returns the count.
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
int fn_8819B818(Q5sNmo20NdStr *s, char chOld, char chNew)
{
    int count = 0;
    if (chOld != chNew) {
        unsigned char copied = 0;
        char *buf = s->data;
        int len = Q5S_NMO20_ND_LEN(buf);
        int i = 0;
        while (i < len) {
            if (buf[i] == chOld) {
                if (!copied) {
                    copied = 1;
                    buf = ts4_string_get_buffer_8819B5F8(s, len);
                }
                buf[i] = chNew;
                count++;
            }
            i++;
        }
        if (copied)
            q5s_nmo20_nd_setlen(s, len);
    }
    return count;
}
