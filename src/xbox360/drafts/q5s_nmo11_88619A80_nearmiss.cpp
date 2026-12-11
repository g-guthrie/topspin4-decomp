/* nearmiss (nmo11 2026-12-02): 2 off at +0x14.
 * Swing_DLL.xex 0x88619A80: a hidden-return handle.
 *   - t = Find(a, b, d, e).
 *   - If t.p, the result is 88281B00(&this, &b, &t, &w30); otherwise null.
 * Blocker: the target emits `stw r6,0xac(r1)` (the home slot of the address-taken param b) before `mr r31,r3`.
 * Mine swaps them.
 * Check: python3 tools/fn_check_ltcg.py <this> with --context src/xbox360/pp1_pool_primer.c --flags /Oc and the
 * matching ??-mangled name (or the C form in work/q5/tmp_nm/nmo11/n9.c).
 * The C++ copy ctor forces the hidden return pointer (a one-word C struct returns in r3).
 * Tried:
 *   - C and C++ member and free-function forms;
 *   - a const-ref callee and a POD key param;
 *   - a pointer to b, a copied local, and an explicit out pointer;
 *   - fewer params;
 *   - /O1, /Os, /O2, /Ox, /Ob0, and LTCG.
 * Siblings 88619B00 and 88619B80 (callees 8860E8C0 and 8860E950) have the same shape and likely the same residue.
 */
typedef unsigned int u32;
struct Q5sNmo11FhHandle { void *p; Q5sNmo11FhHandle() : p(0) {} Q5sNmo11FhHandle(const Q5sNmo11FhHandle &o) : p(o.p) {} };
struct Q5sNmo11FhCtx {
    char pad[0x30]; u32 w30;
    Q5sNmo11FhHandle Find(u32 a, u32 b, u32 d, u32 e);
    Q5sNmo11FhHandle FindBound(u32 a, u32 b, u32 d, u32 e);
};
extern "C" void *ts4_if_call_seq_u32_lbl_88D45B38_88281B00(void *a0, void *a1, void *a2, void *a3);

Q5sNmo11FhHandle Q5sNmo11FhCtx::FindBound(u32 a, u32 b, u32 d, u32 e)
{
    Q5sNmo11FhHandle t = Find(a, b, d, e);
    Q5sNmo11FhHandle r;
    if (t.p) {
        Q5sNmo11FhCtx *cc = this;
        u32 x = w30;
        r.p = ts4_if_call_seq_u32_lbl_88D45B38_88281B00(&cc, &b, &t, &x);
    }
    return r;
}
