/*
 * nmo30 NEAR MISS 887BEA98 (fn_887BEA98, 0xc4): package-manager scan. For each 0x270-byte record in the
 * vector at self+0xbc/0xc0, search its u32 hash list (rec+0/+4) for *key; on hit set self+0xc8 = rec, call
 * fn_887BE998(self, rec+0xc, key, 0,0,0,0, 1.0f) and return 1 (u8). Returns 0 otherwise.
 * Check: TS4_MATCHING_DIR=work/matching-b215 TS4_LTCG_SCRATCH=work/q5/tmp_nm python3 tools/fn_check_ltcg.py
 *   src/xbox360/drafts/q5s_nmo30_887BEA98_nearmiss.cpp fn_887BEA98=0x887BEA98 --flags "/Oc"
 *   --context src/xbox360/pp1_pool_primer.c
 * Best (this file): 10 off. The body, the u8 flag (clrlwi 24), the hoisted 1.0f (pool offset 0, the checker accepts it)
 * and the call all match.
 * Blocker 1 (the head): the target tests `lwz b; lwz e; cmplw b,e; beq`, then RELOADS begin (`lwz r31,0xbc`) and
 * takes end as a `clrrwi r28,r10,0` copy of the tested e. size()!=0 (this file) gives subf/divw. instead.
 * Blocker 2: the inner loop re-reads *key each iteration (the back-branch goes to `lwz r9,0(r29)`), 1 off.
 * Tried, all 42-46 off (no reload, no copy):
 *   - C and C++ `m->b != m->e` / `!empty()` / `begin()!=end()` / `!self(m)->empty()` tests, crossed with end-first or
 *     begin-first locals, member accessors, and `self(m)->e` inline accessors;
 *   - the loop condition re-reading `m->e` / `q5s_pk_end(m)` with no outer if (rotated-guard idea);
 *   - `!found` in the for condition;
 *   - a __forceinline scan helper taking m (or a copy v) after the test;
 *   - a C++ iterator class with ctor, `operator!=(const It&)` and by-value begin()/end().
 * Not yet tried:
 *   - an STL-style `_Myfirst`/`_Mylast` vector header held as a member struct, with size() typed unsigned;
 *   - the test done through a different struct view than the loop.
 */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sPkRec { u32 *hb; u32 *he; u32 w8; char name[0x270 - 0xc]; };
struct Q5sPkIt { Q5sPkRec *p; };
struct Q5sPkMgr { char pad0[0xbc]; Q5sPkRec *b; Q5sPkRec *e; u32 wc4; Q5sPkRec *cur;
  Q5sPkIt begin() { Q5sPkIt i; i.p = b; return i; }
  Q5sPkIt end() { Q5sPkIt i; i.p = e; return i; }
  u32 size() const { return e - b; }
  bool empty() const { return b == e; }
};
extern "C" void fn_887BE998(void *pkgmgr, void *name, u32 *hash, u32 a, u32 b, u32 c, u32 d, float t);
extern "C" u8 fn_887BEA98(Q5sPkMgr *m, u32 *key)
{
    u8 found = 0;
    if (m->size() != 0) {
        Q5sPkRec *r = m->b; Q5sPkRec *end = m->e;
        for (; end != r; ++r) {
            u32 *p, *pe;
            if (found) break;
            pe = r->he;
            for (p = r->hb; pe != p; ++p) {
                if (*p == *key) {
                    m->cur = r;
                    fn_887BE998(m, r->name, key, 0, 0, 0, 0, 1.0f);
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}
