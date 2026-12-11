/* nearmiss: 14 off (LTCG /Oc, no context). nmo21 2026-12-03.
 * 0x881924E0: handler callback: obj = ctx->obj, req = obj+0x40; when obj is busy (+0x80, +0x48, or sub +0x20
 * with its +0x18 set) store 0 to *req->out, else ask req->src's vslot 0x24 when src+0x10 is set (else mark
 * +0x48 = 1 and store 0); then ts4_handler_run_node_881992A8(0, req); return 1.
 * Solved: block layout (busy test in an inline helper returning int; the inline `||` condition puts the
 * busy block last, 34 off); signed tests (int fields, +0x20 an int handle cast to the sub struct).
 * Blocker: REG only: target keeps obj in r10 and the tested fields in r11; ours swaps them throughout.
 * Tried: req read from c->obj before obj, c->obj everywhere, u32 helper return, __forceinline helper,
 * goto form, and tools/regalloc_mutate.py search (975 candidates, depth 3): no candidate below 14.
 * check: fn_check_ltcg.py <this> fn_881924E0=0x881924E0 --flags /Oc */
typedef unsigned int u32;
typedef struct Q5sNmo21HrSrc Q5sNmo21HrSrc;
typedef struct Q5sNmo21HrSrcVt { void *m0[9]; u32 (*m24)(Q5sNmo21HrSrc *); } Q5sNmo21HrSrcVt;
struct Q5sNmo21HrSrc { Q5sNmo21HrSrcVt *vt; u32 pad4[3]; int f10; };
typedef struct Q5sNmo21HrReq { Q5sNmo21HrSrc *src; u32 *out; } Q5sNmo21HrReq;
typedef struct Q5sNmo21HrSub { u32 pad[6]; int f18; } Q5sNmo21HrSub;
typedef struct Q5sNmo21HrObj {
    u32 pad0[8]; int f20; u32 pad24[7]; Q5sNmo21HrReq *req; u32 pad44; int f48; u32 pad4c[13]; int f80;
} Q5sNmo21HrObj;
typedef struct Q5sNmo21HrCtx { Q5sNmo21HrObj *obj; } Q5sNmo21HrCtx;
extern void ts4_handler_run_node_881992A8(void *a, void *p);
static __inline int q5s_nmo21_hr_busy(Q5sNmo21HrObj *o)
{
    if (o->f80 != 0) return 1;
    if (o->f48 != 0) return 1;
    if (o->f20 != 0 && ((Q5sNmo21HrSub *)o->f20)->f18 != 0) return 1;
    return 0;
}
int fn_881924E0(Q5sNmo21HrCtx *c)
{
    Q5sNmo21HrObj *o = c->obj;
    Q5sNmo21HrReq *r = o->req;
    if (q5s_nmo21_hr_busy(o)) {
        *r->out = 0;
    } else {
        Q5sNmo21HrSrc *s = r->src;
        if (s->f10 != 0) {
            *r->out = s->vt->m24(s);
        } else {
            o->f48 = 1;
            *r->out = 0;
        }
    }
    ts4_handler_run_node_881992A8(0, r);
    return 1;
}
