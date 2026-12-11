/*
 * DRAFT (q5s_nmo23, near miss): fn_881FD418, set the string at obj+0x68 from a C string
 * (temporary built by ts4_assign_text_from_c_string, assigned, then released inline).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo23_881FD418_nearmiss.c
 *        fn_881FD418=0x881FD418 --flags /Oc   -> FAIL, size 0x84 vs 0x88
 * Blocker: target loads the temporary into r11 (`lwz r11,0x50(r1)`), so the interlocked decrement
 * lands in r10 and a dead `mr r11,r10` follows; every form here loads it into r9 and decrements
 * straight into r11. This is the mirror of drafts/q5s_nmo23_881F26C0_nearmiss.c (there the target
 * has no `mr` and the candidate does).
 * Tried: inline release helper on the header (below); named long result; helper returning the
 * result; helper taking the slot pointer; direct local Rep with `vt[2]`; `{char *p}` string struct;
 * C++ string with an inline destructor; inline dec wrapper compared in the caller.
 * Same blocker in fn_881FD378 (sibling: build temp, fn_881C31D0(ts4_refslot_get(obj+0x58), &tmp, 0),
 * release inline) and in 185 occurrences of this exact release sequence, none of them matched yet.
 */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo23SnMgr Q5sNmo23SnMgr;
typedef struct Q5sNmo23SnMgrVt { void *m0; void *m4; void (*free)(Q5sNmo23SnMgr *, void *); } Q5sNmo23SnMgrVt;
struct Q5sNmo23SnMgr { Q5sNmo23SnMgrVt *vt; };
typedef struct Q5sNmo23SnStrData { Q5sNmo23SnMgr *mgr; int len; int alloc; long refs; } Q5sNmo23SnStrData;
typedef struct Q5sNmo23SnObj { char pad[0x68]; char *name; } Q5sNmo23SnObj;
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void ts4_if_call_seq_u32_off0_8819B0C8(char **dst, char *const *src);
static __inline void q5s_nmo23_sn_str_release(Q5sNmo23SnStrData *d)
{
    if (_InterlockedDecrement(&d->refs) == 0) d->mgr->vt->free(d->mgr, d);
}

void fn_881FD418(void *self, Q5sNmo23SnObj *o, const char *const *name)
{
    char *tmp;
    (void)self;
    ts4_assign_text_from_c_string(&tmp, *name);
    ts4_if_call_seq_u32_off0_8819B0C8(&o->name, &tmp);
    q5s_nmo23_sn_str_release((Q5sNmo23SnStrData *)tmp - 1);
}
