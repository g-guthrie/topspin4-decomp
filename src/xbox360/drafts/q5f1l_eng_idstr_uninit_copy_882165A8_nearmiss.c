/* nearmiss: 25 off (perm best 22, broken semantics); plain /Oc; blocker: target walks the source with one cursor at &first->str (id read at -4, exit test on cursor-4) and keeps the manager in its own register before r5; ours keeps first and recomputes first+4. Explicit str-cursor spellings get rewritten into a dst-relative index (27-28 off). C++ placement-new with inline copy ctors gives the same 25. */
/* Q5 F1l: Swing_DLL.xex 0x882165A8 (0x78): uninitialized-copy of {id, string} pairs [first, last) to dst; each
 * string is copy-constructed with the source string's manager (or the default manager when it has none). */
typedef unsigned int u32;
typedef struct Q5f1lIdStr { u32 id; u32 *str; } Q5f1lIdStr;
extern u32 fn_881519D0(void);
extern void ts4_string_copy_mgr_8819AFC8(void *dst, void *src, u32 a);
Q5f1lIdStr *ts4_idstr_uninit_copy_882165A8(Q5f1lIdStr *first, Q5f1lIdStr *last, Q5f1lIdStr *dst)
{
    if (first != last) {
        do {
            if (dst != 0) {
                u32 **s;
                int n;
                u32 x;
                dst->id = first->id;
                s = &first->str;
                n = ((int *)*s)[-4];
                x = (u32)n;
                if (n == 0) x = fn_881519D0();
                ts4_string_copy_mgr_8819AFC8(&dst->str, s, x);
            }
            first++;
            dst++;
        } while (first != last);
    }
    return dst;
}
