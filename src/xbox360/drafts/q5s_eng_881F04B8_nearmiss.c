/* nearmiss: 3 off (LTCG, --flags /Oc --context src/xbox360/pp1_pool_primer.c); concrete blocker: the inner `addr < end`
 * test is if-converted into a subfc/subfe/clrlwi setcc in every form tried (nested if, early returns, ternary, int/u8/bool
 * helper, non-inline helper, C++ bool member), while the target keeps cmplw/bge to the shared `li r11,0` block.
 * The outer shape (base test, tail-duplicated clrlwi returns, non-tail vcall slot 0x44 with clrlwi) already matches.
 * nmo9 2026-12-02: goto forms keep the branches (no setcc) but lay the `li 0` block out first (blt to li 1; 4 off):
 * `if (base > addr) goto no; if (addr >= end) goto no; return 1; no: return 0;`, the same as do { break; } while (0),
 * with a result variable, with !(addr < end), with a u8 helper (size 0x78). Yes-first forms (goto yes, nested if
 * with goto no, && chain with goto) are if-converted again (24 off). Main as `if (!base) return vcall` is 23 off.
 * Next: the original is likely the inlined body of the slot-0x44 override (find that implementation in the vtable
 * of the heap class that calls 0x886131F0) compiled in its own TU; match it first and inline it via LTCG context. */
struct Heap;
typedef struct HeapVt { void *s[17]; int (*contains)(struct Heap *, unsigned int); } HeapVt;
typedef struct Heap { HeapVt *vt; char pad[0x164]; int base; unsigned int end; } Heap;
static __inline int in_range(Heap *h, unsigned int addr)
{
    if ((unsigned int)h->base <= addr) {
        if (addr < h->end)
            return 1;
        return 0;
    }
    return 0;
}
unsigned char cc(Heap *h, unsigned int addr)
{
    if (h->base != 0)
        return (unsigned char)in_range(h, addr);
    return (unsigned char)h->vt->contains(h, addr);
}
