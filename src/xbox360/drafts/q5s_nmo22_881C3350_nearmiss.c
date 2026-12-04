/* nearmiss: 10 off (LTCG /Oc); nmo22 2026-12-03. 0x881C3350 (and sibling 0x881C31D0, 28 off, below in
 * the comment): look up a ref (fn_881C2CB8(&r, q, s)); ok = 1; when the ref is null, ok only if the key
 * string is empty (header len at data - 0xC); append the ref to the chain (ts4_ref_chain_append_881C33C0);
 * drop the ref (ts4_if_atomic_interlocked_dec_881876D0); return ok.
 * Residue: the target loads r.p straight into r28 and keeps it across the append; ours either reloads
 * r.p after the call or loads into r11 and copies (mr r28,r11).
 * Tried: C++ smart-pointer temp with dtor, non-POD return, the append as context (inlined) and as
 * flags(/Ob1) context + --include (no change), several p-local placements (work/q5/tmp_nm/nmo22/rq),
 * perm_auto --targeted on d1.c (213 candidates, no gain).
 * 0x881C31D0 (rq/s4.cpp): C++ bool ok + p local gives the subic/subfe/and mask; residue is the same
 * p copy (mr r27,r11) plus r27/r28 swapped between arg and p. Declaration order, if(!(p=r.p)),
 * unconditional dec, unsigned arg, pad locals: no change.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_881C3350=0x881C3350 --flags /Oc */
typedef struct Q5sNmo22RqItem Q5sNmo22RqItem;
typedef struct { Q5sNmo22RqItem *p; } Q5sNmo22RqRef;
typedef struct { int len; } Q5sNmo22RqStrHdr;
typedef struct { char *data; } Q5sNmo22RqStr;
typedef struct Q5sNmo22RqQueue Q5sNmo22RqQueue;
void fn_881C2CB8(Q5sNmo22RqRef *ret, Q5sNmo22RqQueue *q, Q5sNmo22RqStr *s);
void ts4_ref_chain_append_881C33C0(Q5sNmo22RqQueue *q, Q5sNmo22RqRef *r);
void ts4_if_atomic_interlocked_dec_881876D0(void *p);
int fn_881C3350(Q5sNmo22RqQueue *q, Q5sNmo22RqStr *s)
{
    Q5sNmo22RqRef r;
    int ok;
    fn_881C2CB8(&r, q, s);
    ok = 1;
    if (!r.p)
        ok = ((Q5sNmo22RqStrHdr *)s->data)[-3].len ? 0 : ok;
    ts4_ref_chain_append_881C33C0(q, &r);
    if (r.p)
        ts4_if_atomic_interlocked_dec_881876D0(r.p);
    return ok;
}
