/* nmo4 2026-12-02: still 6 off. Tried address-taken copies of count (before/inside the if), of data, of n; named count local; byte-offset forms (off + base, base + n*24); LTCG pool primer and LTCG with the sister's context (q5s_eng_refptr_release.cpp, cx27_gi_a.c, --include both callees): all 6. */
/* nearmiss: 6 off; register numbering only in the shrink arm (target loads count into r11, n*2 into r10; ours swaps). Tried: n<s->count, local count, inline drop_tail helpers (3 forms), C++ member form, /Oc, /Ob1, perm_auto targeted+random ~1000 candidates. Check: python3 tools/fn_check.py <this> ts4_sb18_set_capacity_881C2590=0x881C2590 */
/* eng r15: resize of the 24-byte-ref small buffer (inline storage 0x2d0 bytes, data/count/cap at +0x2d0). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sEngSb18Elem { u32 w[6]; } Q5sEngSb18Elem;
typedef struct Q5sEngSb18 { u8 buf[0x2d0]; Q5sEngSb18Elem *data; u32 count; u32 cap; } Q5sEngSb18;
void *fn_88562DC0(void *dst, const void *src, u32 n);
void ts4_ref_elem24_release_n_881C23E8(Q5sEngSb18Elem *p, u32 n);
void ts4_sb18_grow_881C2660(Q5sEngSb18 *s, u32 n);

/* 0x881C2590 */
void ts4_sb18_set_capacity_881C2590(Q5sEngSb18 *s, u32 n)
{
    if (n <= 0) {
        if (s->data != 0) {
            ts4_ref_elem24_release_n_881C23E8(s->data, s->count);
            s->data = (Q5sEngSb18Elem *)(unsigned long)n;
        }
        s->count = n;
        s->cap = n;
    } else if (n <= s->cap) {
        if (s->count > n) {
            ts4_ref_elem24_release_n_881C23E8(s->data + n, s->count - n);
            fn_88562DC0(s, s->data, s->count * sizeof(Q5sEngSb18Elem));
            s->data = (Q5sEngSb18Elem *)s;
            s->cap = n;
            s->count = n;
        }
    } else {
        ts4_sb18_grow_881C2660(s, n);
    }
}
