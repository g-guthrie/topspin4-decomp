/* Swing_DLL.xex 0x88604860, 0x88604920: byte ring buffer used by the XData streams (same family as
 * q5s_nmo3_nm_xdata_span.c). The buffer lives in a message-pool block (header 8 bytes before buf).
 * 0x88604860 grows the ring to a new size: refused while locked (+0x18) or when the pool is empty; the live bytes
 * are copied to the new block in order (one copy when wr > rd, else tail then head), the old block is released
 * through the message pool service and rd/wr are rebased.
 * 0x88604920 reserves `want` writable bytes: when the free space is short it grows to 2*want + used, falling back to
 * used + want; otherwise it hands out wr and the contiguous span up to the end of the buffer (or `want`).
 * Codegen: the accessors keep the target's operand kinds: ring_used() makes `used + want` load-first, and the
 * second ring_tail()/ring_wr() read is the CL1 clrrwi copy.
 * Route: LTCG (/Oc), context fam3_msg_dtor.cpp + d2e_registry_dispatch_888860A0.c + pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
extern char *ts4_msg_buffer_alloc_88278620(u32 size);

typedef struct Q5sNmo3Ring {
    u32 pad0;
    char *buf;   /* +0x4 */
    char *rd;    /* +0x8 */
    char *wr;    /* +0xc */
    u32 size;    /* +0x10 */
    u32 used;    /* +0x14 */
    u8 locked;   /* +0x18 */
} Q5sNmo3Ring;

/* Swing_DLL.xex 0x88604860 */
int ts4_ring_grow_88604860(Q5sNmo3Ring *r, u32 size)
{
    char *nb;
    if (r->locked)
        return -1;
    nb = ts4_msg_buffer_alloc_88278620(size);
    if (nb == 0)
        return -1;
    if (r->wr > r->rd) {
        memcpy(nb, r->rd, r->used);
    } else {
        u32 first = r->size - (u32)(r->rd - r->buf);
        u32 second = (u32)(r->wr - r->buf);
        memcpy(nb, r->rd, first);
        memcpy(nb + first, r->buf, second);
    }
    if (r->buf != 0) {
        char *old = r->buf;
        ts4_msg_pool_service_get_8864DFF0();
        ts4_registry_dispatch_888860A0(old - 8);
    }
    r->buf = nb;
    r->rd = nb;
    r->size = size;
    r->wr = r->used + nb;
    return (int)size;
}

static __inline u32 q5s_nmo3_ring_used(Q5sNmo3Ring *r) { return r->used; }
static __inline char *q5s_nmo3_ring_wr(Q5sNmo3Ring *r) { return r->wr; }
static __inline u32 q5s_nmo3_ring_free(Q5sNmo3Ring *r) { return r->size - r->used; }
static __inline u32 q5s_nmo3_ring_tail(Q5sNmo3Ring *r) { return (u32)(r->buf - r->wr) + r->size; }

/* Swing_DLL.xex 0x88604920 */
u8 ts4_ring_reserve_88604920(Q5sNmo3Ring *r, char **out, u32 *outn, u32 want)
{
    if (q5s_nmo3_ring_free(r) < want) {
        if (ts4_ring_grow_88604860(r, want * 2 + r->used) < 0
            && ts4_ring_grow_88604860(r, q5s_nmo3_ring_used(r) + want) < 0)
            return 0;
        *out = r->wr;
        *outn = want;
        return 1;
    }
    if (q5s_nmo3_ring_tail(r) < want) {
        char *w = q5s_nmo3_ring_wr(r);
        u32 t = q5s_nmo3_ring_tail(r);
        *out = w;
        *outn = t;
        return 1;
    }
    *out = r->wr;
    *outn = want;
    return 1;
}
