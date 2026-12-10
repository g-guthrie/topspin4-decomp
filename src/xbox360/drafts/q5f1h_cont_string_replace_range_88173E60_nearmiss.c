/* nearmiss: 2 off (perm best 2); two stbx operand orders in the non-self path (target stbx r7,r11,r8 / stbx r9,r11,r10, mine offset-first).
 * F1i retry: the order is insensitive to dead pad locals (outer function top, between the two calls, inside the
 * replace helper), to ten spellings of the copy loop (named cursors, while/post-increment, value temp); a named
 * delta/base local changes the loop shape entirely (45 off). */
/* Swing_DLL.xex 0x88173E60: STLport string::replace(first, last, f, l) on the heap-backed byte string (cont):
 * overwrite [first, last) with [f, l). The source may point into the string itself. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct ContString { char *first; char *last; char *capacity; } ContString;
void ts4_if_call_seq_u32_off4_881505A8(ContString *self, char *first, char *last);                    /* erase(first, last) */
void ts4_string_insert_range_88174008(ContString *self, char *pos, const char *from, const char *to); /* insert(pos, from, to) */
void *fn_88562DC0(void *dst, const void *src, u32 n);                                                  /* memmove */

static __forceinline u8 q5f1h_str_inside(const ContString *self, const char *s)
{
    return s >= self->first && s < self->last;
}
static __forceinline void q5f1h_str_copy(const char *f, const char *l, char *result)
{
    for (; f != l; ++f, ++result) *result = *f;
}
static __forceinline void q5f1h_str_move(char *dst, const char *src, u32 n)
{
    if (n) fn_88562DC0(dst, src, n);
}
static __forceinline void q5f1h_str_insert(ContString *self, char *pos, const char *f, const char *l)
{
    if (f != l) ts4_string_insert_range_88174008(self, pos, f, l);
}
static __forceinline ContString *q5f1h_str_replace(ContString *self, char *first, char *last, const char *f, const char *l, u8 self_ref)
{
    const int n = l - f;
    const int len = last - first;
    if (len >= n) {
        q5f1h_str_copy(f, l, first);
        ts4_if_call_seq_u32_off4_881505A8(self, first + n, last);
    } else {
        const char *m = f + len;
        if (!self_ref || l <= first || f >= last) {
            q5f1h_str_copy(f, m, first);
            q5f1h_str_insert(self, last, m, l);
        } else {
            const int off_dest = first - self->first;
            const int off_src = f - self->first;
            q5f1h_str_insert(self, last, m, l);
            q5f1h_str_move(self->first + off_dest, self->first + off_src, n);
        }
    }
    return self;
}
ContString *ts4_string_replace_range_88173E60(ContString *self, char *first, char *last, const char *f, const char *l)
{
    if (q5f1h_str_inside(self, f)) return q5f1h_str_replace(self, first, last, f, l, 1);
    return q5f1h_str_replace(self, first, last, f, l, 0);
}
