/* nmo11 2026-12-02: still 1 off (add operand order). Also tried: lever A (address-taken local copy) on the index and the base, lever J (inline accessor), a pointer to the field (lever N), int/u32 casts on the offset, and a volatile offset local. None moved it. */
/* nearmiss (nmo8 2026-12-02): 1 off on plain /Oc, also LTCG /Oc and /Ob0 /Oc (/O1, /Os, /O2 give size 0x2a4).
 * Swing_DLL.xex 0x889C4B20 (0x27C): tick over the entry list at +0x14..+0x18 and switch on the entry id:
 *   - 0xC21188CD: every e->period ticks, build a message (0x889C6600) and fill it from e+0x18 (0x889C45B8);
 *   - 0x4FB34327: same period test; bump lbl_88D4936C, build a message and fill it from that counter (0x889C6888);
 *   - 0x196A94DE: fetch bytes via (*(e+0x10))->vt[10]; when they differ (inline memcmp) from l->base + e->off,
 *     copy them over (0x88562DC0) and send a message filled from e+0x10.
 *   Each send is the 889C5950 block: send on e->link->conn, release (0x888860A0), clear the slot.
 * What got here:
 *   - AF one-word struct id;
 *   - AH: the 16-byte message ref slot (target slots 0x50/0x60/0x70) is `volatile`;
 *   - case 0x4FB34327 first in source (other source orders put lis lbl_88D4936C first: 9 off);
 *   - memcmp intrinsic for the compare loop;
 *   - a volatile read of l->base fixes the load order (3 off -> 1 off).
 * Remaining blocker: target `add r3, r9, r10` (off + base, with base loaded first); every form tried emits the
 * first-loaded operand first (add r3, r10, r9).
 * nmo9 2026-12-02: still 1 off. Tried `&(*(u8 *volatile *)&l->base)[e->off]` (1), a u32 off local first (1),
 * `e->off + volatile base` (1), a `u8 *volatile *pb = &l->base` pointer-to-field with an index (3).
 * Tried: operand order, index form, += form, inline helpers, swapped pointer/offset field types (e->ptr + l->off),
 * volatile on either or both fields, int casts, memcmp/copy inline at both sites, C++. */
#ifdef _MSC_VER
extern int memcmp(const void *a, const void *b, unsigned int n);
#else
#include <string.h>
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8MsEng { char pad[0x27c]; u32 f27c; } Q5sNmo8MsEng;
typedef struct Q5sNmo8MsId { u32 value; } Q5sNmo8MsId;
typedef struct Q5sNmo8MsMsg { u32 len; } Q5sNmo8MsMsg;
typedef struct Q5sNmo8MsMsgRef { Q5sNmo8MsMsg *p; u32 a, b, c; } Q5sNmo8MsMsgRef;
typedef struct Q5sNmo8MsConn { u32 f0; void *sock; } Q5sNmo8MsConn;
typedef struct Q5sNmo8MsLink { Q5sNmo8MsConn *conn; } Q5sNmo8MsLink;
typedef struct Q5sNmo8MsObj { void **vt; } Q5sNmo8MsObj;
typedef u8 *(*Q5sNmo8MsGetFn)(Q5sNmo8MsObj *o, void *slot, u32 a, int b);
typedef struct Q5sNmo8MsEntry { u32 f0; Q5sNmo8MsLink *link; u32 id; u32 fc; union { int period; Q5sNmo8MsObj *obj; } u10; int count; u8 data18[8]; u32 off; u32 len; } Q5sNmo8MsEntry;
typedef struct Q5sNmo8MsList { u8 pad[0x14]; Q5sNmo8MsEntry **begin; Q5sNmo8MsEntry **end; u8 pad1c[4]; u8 *base; } Q5sNmo8MsList;
extern Q5sNmo8MsEng *lbl_88D45B1C;
extern int lbl_88D4936C;
extern void *fn_889C6600(volatile Q5sNmo8MsMsgRef *out, Q5sNmo8MsId id, u32 x, u32 time);
extern void fn_889C6888(volatile Q5sNmo8MsMsgRef *out, void *data);
extern void fn_889C45B8(void *self, volatile Q5sNmo8MsMsgRef *out);
extern void fn_884F0350(void *sock, Q5sNmo8MsMsg *m, u32 len, u32 flags);
extern void fn_888860A0(Q5sNmo8MsMsg *m);
extern void fn_88562DC0(void *d, const void *s, u32 n);

void ts4_msg_list_tick3_889C4B20(Q5sNmo8MsList *l)
{
    Q5sNmo8MsEntry **end = l->end;
    Q5sNmo8MsEntry **it;
    for (it = l->begin; it != end; it++) {
        Q5sNmo8MsEntry *e = *it;
        switch (e->id) {
        case 0x4FB34327u:
            if (++e->count % e->u10.period == 0) {
                volatile Q5sNmo8MsMsgRef msg;
                Q5sNmo8MsId id;
                Q5sNmo8MsConn *c;
                lbl_88D4936C++;
                id.value = 0x4FB34327u;
                fn_889C6600(&msg, id, e->fc, lbl_88D45B1C->f27c);
                fn_889C6888(&msg, &lbl_88D4936C);
                c = e->link->conn;
                {
                    Q5sNmo8MsMsg *p = msg.p;
                    if (c) fn_884F0350(c->sock, p, p->len, 0);
                    if (p) { fn_888860A0(p); msg.p = 0; }
                }
            }
            break;
        case 0xC21188CDu:
            if (++e->count % e->u10.period == 0) {
                volatile Q5sNmo8MsMsgRef msg;
                Q5sNmo8MsId id;
                Q5sNmo8MsConn *c;
                id.value = 0xC21188CDu;
                fn_889C6600(&msg, id, e->fc, lbl_88D45B1C->f27c);
                fn_889C45B8(e->data18, &msg);
                c = e->link->conn;
                {
                    Q5sNmo8MsMsg *p = msg.p;
                    if (c) fn_884F0350(c->sock, p, p->len, 0);
                    if (p) { fn_888860A0(p); msg.p = 0; }
                }
            }
            break;
        case 0x196A94DEu: {
            Q5sNmo8MsObj *o = e->u10.obj;
            u8 *src = ((Q5sNmo8MsGetFn)o->vt[10])(o, &e->u10, e->count, 1);
            u8 *dst = *(u8 *volatile *)&l->base + e->off;
            u32 len = e->len;
            int d = 0;
            d = memcmp(src, dst, len);
            if (d != 0) {
                volatile Q5sNmo8MsMsgRef msg;
                Q5sNmo8MsId id;
                Q5sNmo8MsConn *c;
                u8 *last = len + src;
                if (last != src) fn_88562DC0(dst, src, last - src);
                id.value = 0x196A94DEu;
                fn_889C6600(&msg, id, e->fc, lbl_88D45B1C->f27c);
                fn_889C45B8(&e->u10, &msg);
                c = e->link->conn;
                {
                    Q5sNmo8MsMsg *p = msg.p;
                    if (c) fn_884F0350(c->sock, p, p->len, 0);
                    if (p) { fn_888860A0(p); msg.p = 0; }
                }
            }
            break;
        }
        }
    }
}
