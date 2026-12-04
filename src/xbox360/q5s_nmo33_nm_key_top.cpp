/* nmo33 2026-12-03: 887F1F00 key-stack top. Returns the entry resolved from
 * the last u32 key of self->cur's self-relative array, or 0 when empty.
 * Lever: single-exit `if (r && r->off != -1 && self->cur->get()->n > 0)`;
 * early returns put the return-0 block first (23 off). The re-read through
 * self->cur gives the late-CSE clrrwi copy.
 * Supersedes eq_q5_gameplay_small_c.c ts4_stack_top_887F1F00 (21-off byte-gap).
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo33_nm_key_top.cpp
 *        ts4_kt_top_887F1F00=0x887F1F00 --flags /Oc
 */
typedef unsigned int u32;
struct Q5sNmo33KtpArr { int off; u32 n; };
struct Q5sNmo33KtpRel { int off; Q5sNmo33KtpArr *get() { return (Q5sNmo33KtpArr *)((char *)this + off); } };
struct Q5sNmo33KtpObj { void *vt; char pad[0xe0 - 4]; Q5sNmo33KtpRel *cur; };
extern "C" void *fn_887F0CA0(void *, const u32 *);
static __inline u32 *q5s_nmo33_ktp_end(Q5sNmo33KtpArr *a)
{
    u32 *p = 0;
    if (a->off != -1)
        p = (u32 *)((char *)a + a->off) + a->n;
    return p;
}
extern "C" void *ts4_kt_top_887F1F00(Q5sNmo33KtpObj *self)
{
    Q5sNmo33KtpRel *r = self->cur;
    if (r && r->off != -1 && self->cur->get()->n > 0)
        return fn_887F0CA0(self, q5s_nmo33_ktp_end(self->cur->get()) - 1);
    return 0;
}
