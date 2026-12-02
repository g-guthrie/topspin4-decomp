/* 0x88195858: create a runner request (kind 9) and post it. Allocates from the runner system's pool at
 * +0x44 (system created through fn_88195368 when lbl_88D3E3A8 is null), constructs it with
 * ts4_call_seq_lbl_880DD434_88193BE0, stores a counted reference in *ret, sets kind (+0x0C) = 9, the id
 * word (+0x40) and the callback reference (+0x64), copies the 24-byte by-value argument block into
 * +0x4C, assigns the owner reference (+0x20) and posts it with fn_88196708(req, flags).
 * Route: LTCG, /Oc. The field setup goes through two inline setters taking the request pointer, which
 * gives the target's single reload of ret->p per setter. */
typedef unsigned int u32;
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
typedef struct Q5sNmo18RqSys { u32 f0; char *pools; } Q5sNmo18RqSys;
extern Q5sNmo18RqSys *lbl_88D3E3A8;
extern void fn_88195368(void);
extern void *fn_8818A3E0(void *pool);
typedef struct Q5sNmo18RqArgs { u32 w[6]; } Q5sNmo18RqArgs;
typedef struct Q5sNmo18RqReq {
    void *vt;
    long refs;
    u32 f8;
    u32 kind;
    u32 f10[4];
    void *owner;
    u32 f24[7];
    u32 id;
    u32 f44[2];
    Q5sNmo18RqArgs args;
    void *cb;
} Q5sNmo18RqReq;
extern Q5sNmo18RqReq *ts4_call_seq_lbl_880DD434_88193BE0(void *mem);
extern void ts4_counted_ptr_assign_881C38D0(void *dst, void *src);
extern void fn_88196708(Q5sNmo18RqReq *r, u32 flags);
typedef struct Q5sNmo18RqRef { Q5sNmo18RqReq *p; } Q5sNmo18RqRef;
static __inline void q5s_nmo18_rq_set_kind(Q5sNmo18RqReq *r, u32 id, void *cb)
{
    r->kind = 9;
    r->id = id;
    ts4_counted_ptr_assign_881C38D0(&r->cb, cb);
}
static __inline void q5s_nmo18_rq_set_args(Q5sNmo18RqReq *r, Q5sNmo18RqArgs *args, void *owner)
{
    r->args = *args;
    ts4_counted_ptr_assign_881C38D0(&r->owner, owner);
}
Q5sNmo18RqRef *ts4_runner_post_request_88195858(Q5sNmo18RqRef *ret, void *owner, Q5sNmo18RqArgs args, u32 id, void *cb, u32 flags)
{
    void *mem;
    Q5sNmo18RqReq *p;
    if (lbl_88D3E3A8 == 0) fn_88195368();
    mem = fn_8818A3E0(lbl_88D3E3A8->pools + 0x44);
    p = mem != 0 ? ts4_call_seq_lbl_880DD434_88193BE0(mem) : 0;
    ret->p = p;
    if (p != 0) _InterlockedIncrement(&p->refs);
    q5s_nmo18_rq_set_kind(ret->p, id, cb);
    q5s_nmo18_rq_set_args(ret->p, &args, owner);
    fn_88196708(ret->p, flags);
    return ret;
}
