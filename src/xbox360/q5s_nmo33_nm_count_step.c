/* q5s nmo33 0x887E8280 (0x128, LTCG /Oc, no context): one counting step. When the request's counter (+0xc ->
 * +0xc) is zero, reset through fn_887E72E0(self, 2, 0) and return !ts4_msg_dispatch_887E6638(self, r, info, 1, 0, d).
 * Otherwise, when the block (+0x11c) is on (+0xd6) and either its mode (+0xe8) is 10 or info->limit (+0x1c)
 * minus the counter is 10, post key 0xB848A48A to the global sink lbl_88D45A24 (vslot 11). If
 * fn_887DEDE0(self, r, info) fails return 1; if the limit is set (!= -1) and reached, latch +0x125 and
 * return 1; else return the latch. Straight C, matched as written. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33CsCnt { char pad[0xc]; int n; } Q5sNmo33CsCnt;
typedef struct Q5sNmo33CsReq { char pad[0xc]; Q5sNmo33CsCnt *cnt; } Q5sNmo33CsReq;
typedef struct Q5sNmo33CsInfo { char pad[0x1c]; int limit; } Q5sNmo33CsInfo;
typedef struct Q5sNmo33CsBlk { char pad[0xd6]; u8 on; char padd7[0xe8 - 0xd7]; int mode; } Q5sNmo33CsBlk;
typedef struct Q5sNmo33CsSelf { char pad[0x11c]; Q5sNmo33CsBlk *blk; char pad120[5]; u8 done; } Q5sNmo33CsSelf;
typedef struct Q5sNmo33CsSink Q5sNmo33CsSink;
typedef struct Q5sNmo33CsSinkVt { void *s[11]; void (*post)(Q5sNmo33CsSink *self, u32 *key, int a); } Q5sNmo33CsSinkVt;
struct Q5sNmo33CsSink { Q5sNmo33CsSinkVt *vt; };
extern Q5sNmo33CsSink *lbl_88D45A24;
extern void fn_887E72E0(Q5sNmo33CsSelf *self, int a, int b);
extern u8 ts4_msg_dispatch_887E6638(Q5sNmo33CsSelf *self, Q5sNmo33CsReq *r, Q5sNmo33CsInfo *i, int a, int b, int d);
extern u8 fn_887DEDE0(Q5sNmo33CsSelf *self, Q5sNmo33CsReq *r, Q5sNmo33CsInfo *i);
u8 ts4_count_limit_step_887E8280(Q5sNmo33CsSelf *self, Q5sNmo33CsReq *r, Q5sNmo33CsInfo *info, int d)
{
    Q5sNmo33CsCnt *c = r->cnt;
    Q5sNmo33CsBlk *k;
    if (c->n == 0) {
        fn_887E72E0(self, 2, 0);
        return !ts4_msg_dispatch_887E6638(self, r, info, 1, 0, d);
    }
    k = self->blk;
    if (k->on && (k->mode == 10 || info->limit - c->n == 10)) {
        u32 key = 0xB848A48Au;
        lbl_88D45A24->vt->post(lbl_88D45A24, &key, 1);
    }
    if (!fn_887DEDE0(self, r, info))
        return 1;
    if (info->limit != -1 && c->n >= info->limit) {
        self->done = 1;
        return 1;
    }
    return self->done != 0;
}
