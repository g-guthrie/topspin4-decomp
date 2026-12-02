/* nmo3 2026-12-02: still 2 off. New tries (/O1): address-taken hr (*ph=..., lever A) in either arm order (2); cap local assigned after hr in the arms fixes the arm li order but then the count zero gets li r10 hoisted above stw cap (3, also with cap-cap / zero local / &a->capacity pointer); stores duplicated in both arms (12); early return per arm (14); two separate ifs or ternaries (17); goto arms (2). Analysis: in the draft form the success arm is li r11,0x10; stw; li r3(phi copy at block end), and the stw is tail-merged later, so li r3 lands last; the target needs hr defined before the 0x10 while the capacity store stays in the arm. */
/* Swing_DLL.xex 0x88593848: allocate a 16-pointer chunk array (near miss, 2 off under /O1).
 * Remaining diff: in the success arm the target sets r3 = 0 before r11 = 0x10; ours the other way, in either source order.
 * nearmiss: 2 off; blocker: success-arm li r3,0 / li r11,0x10 order. Same 2 off as a C++ member (with and without the
 * unused second argument the caller passes in r4), with hr/capacity in either order, /Os /Oc /O2, ternaries, early init,
 * early-return arms (14+ off) and a cap local (3 off); in-class Alloc(n) helpers are not inlined under /O1.
 * perm_auto --targeted 600 s on the cap-local form: no improvement over 3. Odds improve only with a new scheduling rule
 * for two constant loads that merge into a phi (compare the other li-pair swaps in regalloc.md). */
typedef unsigned int u32;
typedef struct ChunkArray { void **items; u32 capacity; u32 count; } ChunkArray;

void *fn_88888668(u32 size, u32 tag);

/* Allocate room for 16 pointers (tag 0x24970000); E_OUTOFMEMORY on failure. */
long fn_88593848(ChunkArray *a)
{
    long hr;
    a->items = fn_88888668(0x80, 0x24970000);
    if (a->items != 0) {
        hr = 0;
        a->capacity = 0x10;
    } else {
        hr = 0x8007000E;
        a->capacity = 0;
    }
    a->count = 0;
    return hr;
}
