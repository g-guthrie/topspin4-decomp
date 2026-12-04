/* nearmiss: 1 off; blocker is the split, not the source: the target's in-loop `lis r10,0x88c4` at 0x88265E08 carries
 * no REFHI relocation (the first one at 0x88265DE4 does), so the candidate's correct `lis` (REFHI lbl_88C47600) can
 * never compare equal (same class as matching-tips "Literal loads with no relocation in the split"). Every other
 * instruction matches. Fix: add the missing REFHI/REFLO pair at 0x88265E08/0x88265DE8 in the split, then re-check.
 * Check: fn_check_ltcg.py <abs> fn_88265DB8=0x88265DB8 --flags /Oc --context src/xbox360/pp1_pool_primer.c
 * Swing_DLL.xex 0x88265DB8: random_shuffle over u32 [first, last) with the global rand(n) function pointer. */
typedef unsigned int u32;
typedef int (*Ts4RandN)(int n);
extern Ts4RandN lbl_88C47600;
void fn_88265DB8(u32 *first, u32 *last)
{
    u32 *i;
    if (first == last) return;
    for (i = first + 1; i != last; ++i) {
        int j = lbl_88C47600((int)(i - first) + 1);
        u32 t = *i;
        *i = first[j];
        first[j] = t;
    }
}
