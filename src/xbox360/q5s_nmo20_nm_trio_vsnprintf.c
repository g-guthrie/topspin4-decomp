/* Swing_DLL.xex 0x8819C9A8 (size 0x6c): trio_vsnprintf. Formats into buffer through
 * TrioFormat (fn_8819F480) with the string output callback, limit max - 1, and
 * terminates the buffer when max > 0.
 * Matching notes: buffer and args are copied into locals (args first) whose
 * addresses are passed; the max - 1 limit is an inline helper ternary, which
 * MSVC turns into the branchless subfic/subfe/and select.
 * lib4_trio.c still carries an unmatched copy named lib4_trio_vsnprintf_8819C9A8.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo20_nm_trio_vsnprintf.c
 *        lib4_trio_vsnprintf_8819C9A8=0x8819C9A8 --flags /Oc
 */
typedef char *va_list;
typedef struct trio_class_t trio_class_t;
extern int fn_8819F480(void *destination, int destinationSize, void (*OutStream)(trio_class_t *, int),
                const char *format, va_list *arglist);
extern void ts4_if_get_u32_off18_8819F5A8(trio_class_t *self, int output);
static __inline int q5s_nmo20_tv_limit(unsigned int max) { return max > 0 ? (int)max - 1 : 0; }
int lib4_trio_vsnprintf_8819C9A8(char *buffer, unsigned int max, const char *format, va_list args)
{
    int status;
    va_list a = args; char *b = buffer;
    status = fn_8819F480(&b, q5s_nmo20_tv_limit(max), ts4_if_get_u32_off18_8819F5A8, format, &a);
    if (max > 0)
        *b = 0;
    return status;
}