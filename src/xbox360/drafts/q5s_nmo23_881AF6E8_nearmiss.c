/* nmo23 near-miss draft: 0x881AF6E8 std::copy for a 44-byte item {u32; u8; u32 x9} (count = (l-f)/0x2c,
 * memberwise per-field copy, returns d). Called by me_ts4_vec44_assign_881AE140.c as fn_881AF6E8 (keep name).
 * Status: ~34 off (loop shape). Target: `mr r3,r5; divw.; blelr`, src base f+8, dst in r3, and one
 * store (+8) through stwx (d-f)+p.
 * Check: python3 tools/fn_check_ltcg.py <this> fn_881AF6E8=0x881AF6E8 --flags /Oc
 * Tried (nmo23): struct copy (memcpy call); C memberwise (src-4 lwzu loop); C++ memberwise operator=;
 *   Item{u32,u8,Sub9} with trivial/user Sub operator= (word loop / d-4 base); Sub8 split;
 *   /O1 /Os /Ot (no change).
 */
typedef unsigned int u32;
typedef struct Q5sNmo23CpItem { u32 a; unsigned char b; u32 c, d, e, f, g, h, i, j, k; } Q5sNmo23CpItem;
Q5sNmo23CpItem *fn_881AF6E8(const Q5sNmo23CpItem *f, const Q5sNmo23CpItem *l, Q5sNmo23CpItem *d)
{
    int n;
    for (n = l - f; n > 0; --n) {
        d->a = f->a; d->b = f->b; d->c = f->c; d->d = f->d; d->e = f->e;
        d->f = f->f; d->g = f->g; d->h = f->h; d->i = f->i; d->j = f->j; d->k = f->k;
        ++d;
        ++f;
    }
    return d;
}
