/* nmo23 near-miss draft: 0x881E2CC0 string operator+(char ch, const string &s)
 * (hidden-return out; out->p = mgr(s)->vt[4]() + 0x10; concat(out,&c,1,s.p,len(s))).
 * Status: 2 off (register only): target `addi r7,r3,0x10 / stw r7,0(r31)`, ours r8.
 * Check: python3 tools/fn_check_ltcg.py <this> fn_881E2CC0=0x881E2CC0 --flags /Oc
 * Tried (nmo23): plain out (6 off: lwz r6,0(r29) scheduled after store); __restrict out (2 off);
 *   __restrict on both params; sp/np/len locals in several orders (2-8 off); unprototyped
 *   concat decl; static inline init helper; char buf[1]; np += 0x10 split; char c at top
 *   (adds a frame slot, 23 off); C++ extern "C" return-by-value class (same 6 off).
 * Untried: C++ class with inline copy ctor/operator+ friend in a real string header model;
 *   the fam5 6-arg concat trick (extra np arg) - would likely force r8.
 */
typedef unsigned int u32;
typedef struct Q5sNmo23ScStr { char *p; } Q5sNmo23ScStr;
typedef struct Q5sNmo23ScMgr Q5sNmo23ScMgr;
typedef struct Q5sNmo23ScMgrVt { void *f0, *f4, *f8, *fc; char *(*nil)(Q5sNmo23ScMgr *m); } Q5sNmo23ScMgrVt;
struct Q5sNmo23ScMgr { Q5sNmo23ScMgrVt *vt; };
extern void ts4_string_assign_concat_8819B4C8(Q5sNmo23ScStr *self, const char *a, u32 na, const char *b, u32 nb);
Q5sNmo23ScStr *fn_881E2CC0(Q5sNmo23ScStr *__restrict out, char ch, const Q5sNmo23ScStr *str)
{
    Q5sNmo23ScMgr *m = *(Q5sNmo23ScMgr **)(str->p - 0x10);
    char *np = m->vt->nil(m) + 0x10;
    const char *sp;
    char c = ch;
    sp = str->p;
    out->p = np;
    ts4_string_assign_concat_8819B4C8(out, &c, 1, sp, *(u32 *)(sp - 0xc));
    return out;
}
