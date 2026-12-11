/* nearmiss: ~49 off; inlined strcmp loop: MSVC strength-reduces the two byte pointers into one difference IV (subf + lbzx) while the target keeps two pointers (mr r11,r4; lbz/lbz; two addi). do/while, pointer copies and char/u8 mixing did not stop the reduction; plain and LTCG routes same. */
/* 0x881C3AD8: binary search (CRT bsearch shape) for name in a self-relative sorted string table:
 * t = *self; t[0] = count; t[2..] = per-entry offsets into the string area that starts at word
 * t[count + 2] + count + 3; each entry's name is at +6. Returns the index or -1.
 * Caller: ts4_table_slot_store_881C3C00. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif

INL int eng_strcmp(const u8 *a0, const u8 *b0)
{
    const char *a = (const char *)a0;
    const u8 *b = b0;
    int r;
    do {
        int c = *(const u8 *)a;
        r = c - *b;
        if (c == 0) break;
        ++a;
        ++b;
    } while (r == 0);
    return r;
}

int ts4_strtab_bsearch_881C3AD8(u32 **self, const u8 *name)
{
    u32 *t = *self;
    int num = (int)t[0];
    u32 *offs = t + 2;
    u8 *strs = (u8 *)(t + (t[num + 2] + num + 3));
    int lo = 0;
    int hi = num - 1;
    while (lo <= hi) {
        int half = num / 2;
        if (half != 0) {
            int mid = lo + ((num & 1) ? half : half - 1);
            int r = eng_strcmp(name, strs + offs[mid] + 6);
            if (r == 0) return mid;
            if (r < 0) {
                hi = mid - 1;
                num = (num & 1) ? half : half - 1;
            } else {
                lo = mid + 1;
                num = half;
            }
        } else if (num != 0) {
            return eng_strcmp(name, strs + offs[lo] + 6) ? -1 : lo;
        } else {
            break;
        }
    }
    return -1;
}
