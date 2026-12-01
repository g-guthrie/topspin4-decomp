/* Index of a value in the sorted 256-entry int table lbl_8803DE38: an eight-step binary search
 * on pointer midpoints, stored as a byte (eng subsystem, Q5S round 3). */
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int uptr;
#else
typedef unsigned long uptr;
#endif

extern const int lbl_8803DE38[256];

#define TS4_MIDPOINT(lo, hi) ((const int *)(((uptr)(lo) >> 1) + ((uptr)(hi) >> 1)))
#define TS4_LUT_STEP() \
    mid = TS4_MIDPOINT(lo, hi); \
    if (k > *mid) \
        lo = mid; \
    else \
        hi = mid;

/* 0x881A7660 */
void ts4_lut256_index_881A7660(u8 *out, const int *value)
{
    int k = *value;
    const int *lo = lbl_8803DE38;
    const int *hi = lbl_8803DE38 + 256;
    const int *mid = lbl_8803DE38 + 128;
    if (k > *mid)
        lo = mid;
    else
        hi = mid;
    TS4_LUT_STEP()
    TS4_LUT_STEP()
    TS4_LUT_STEP()
    TS4_LUT_STEP()
    TS4_LUT_STEP()
    TS4_LUT_STEP()
    mid = TS4_MIDPOINT(lo, hi);
    if (k > *mid)
        mid++;
    *out = (u8)(mid - lbl_8803DE38);
}
