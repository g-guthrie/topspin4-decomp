/* Swing_DLL.xex 0x8819AF40 (size 0x6c): wide trio_vsnprintf (16-bit characters).
 * Formats into buffer through lib4_trio_wide_TrioFormat_881A1CE0 with the wide
 * output callback, limit max - 1, and terminates the buffer when max > 0.
 * Same shape as lib4_trio_vsnprintf_8819C9A8 (args/buffer copied to locals,
 * inline ternary helper for the limit).
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo20_nm_trio_wide_vsnprintf.c
 *        lib4_trio_wide_vsnprintf_8819AF40=0x8819AF40 --flags /Oc
 */
typedef char *va_list;
typedef unsigned short trio_wchar_t;
typedef struct trio_class_t trio_class_t;
extern int lib4_trio_wide_TrioFormat_881A1CE0(void *destination, int destinationSize,
                                              void (*OutStream)(trio_class_t *, int), const trio_wchar_t *format,
                                              va_list *arglist);
extern void ts4_if_get_u32_off18_881A1D78(trio_class_t *self, int output);
static __inline int q5s_nmo20_tw_limit(unsigned int max) { return max > 0 ? (int)max - 1 : 0; }
int lib4_trio_wide_vsnprintf_8819AF40(trio_wchar_t *buffer, unsigned int max, const trio_wchar_t *format, va_list args)
{
    int status;
    va_list a = args;
    trio_wchar_t *b = buffer;
    status = lib4_trio_wide_TrioFormat_881A1CE0(&b, q5s_nmo20_tw_limit(max), ts4_if_get_u32_off18_881A1D78, format, &a);
    if (max > 0)
        *b = 0;
    return status;
}
