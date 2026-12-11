/* Swing_DLL.xex 0x88177EC8: std::vector<12-byte byte string>::_M_fill_insert (STLport shape): insert n copies
 * of *x before pos, in place when capacity allows (through a string temporary), else through the reallocating
 * insert 0x881617C8. Plain route, /Oc.
 * Codegen notes: the temporary's text pointer stays in a register up to its release (r23) only when the compiler
 * knows nothing after the constructor writes it: the string constructor is declared __declspec(noalias) (as in
 * q5s_nmo25_nm_script_text_arg.cpp) and std::fill 0x88178080 is visible as a COMDAT inline copy (it only reads
 * its value argument). Without either the pointer is reloaded from the stack (92 off). This file must not be
 * linked with q5s_cont_r10_string_fill.c. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1H_NOALIAS __declspec(noalias)
#define Q5F1H_COMDAT __inline
#else
#define Q5F1H_NOALIAS
#define Q5F1H_COMDAT static inline
#define __forceinline inline
#endif
typedef struct Q5f1hText { char *first; char *last; char *capacity; } Q5f1hText;
typedef struct Q5f1hTextVec { Q5f1hText *first; Q5f1hText *last; Q5f1hText *end; } Q5f1hTextVec;
Q5F1H_NOALIAS void ts4_assign_formatted_text(Q5f1hText *dst, const char *text);
Q5f1hText *ts4_string_assign_string_88150600(Q5f1hText *self, const Q5f1hText *other);
void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */
Q5f1hText *ts4_string_append_range_8816C930(Q5f1hText *self, const char *from, const char *to);

/* 0x88178080 (matched in q5s_cont_r10_string_fill.c): std::fill over byte strings, a COMDAT template instance.
 * Its body has to be visible here (as an inline definition the compiler chooses not to inline) so that the
 * caller knows the fill value is only read; see the header note. */
static __forceinline void q5f1h_text_move(char *dst, const char *src, u32 n)
{
    if (n)
        fn_88562DC0(dst, src, n);
}
static __forceinline void q5f1h_text_erase(Q5f1hText *self, char *first, char *last)
{
    if (first != last) {
        q5f1h_text_move(first, last, (u32)(self->last - last) + 1);
        self->last = first + (self->last - last);
    }
}
static __forceinline void q5f1h_text_assign(Q5f1hText *self, const Q5f1hText *other)
{
    if (other != self) {
        const char *to = other->last;
        const char *from = other->first;
        char *cur = self->first;
        while (from != to && cur != self->last) {
            *cur = *from;
            ++from;
            ++cur;
        }
        if (from == to)
            q5f1h_text_erase(self, cur, self->last);
        else
            ts4_string_append_range_8816C930(self, from, to);
    }
}
Q5F1H_COMDAT void ts4_string_fill_range_88178080(Q5f1hText *first, Q5f1hText *last, const Q5f1hText *value)
{
    for (; first != last; ++first)
        q5f1h_text_assign(first, value);
}
void ts4_destroy_owned_object(void *p);
void ts4_vector_realloc_insert_881617C8(Q5f1hTextVec *v, Q5f1hText *where, const Q5f1hText *val, u32 n, unsigned char at_end);

static __forceinline Q5f1hText *q5f1h_text_ucopy(Q5f1hText *first, Q5f1hText *last, Q5f1hText *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) ts4_assign_formatted_text(dest, first->first);
    return dest;
}
static __forceinline void q5f1h_text_ufill_n(Q5f1hText *dest, u32 n, const Q5f1hText *val)
{
    for (; n; --n, ++dest)
        if (dest) ts4_assign_formatted_text(dest, val->first);
}
static __forceinline void q5f1h_text_copy_backward(Q5f1hText *first, Q5f1hText *last, Q5f1hText *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        ts4_string_assign_string_88150600(--result, --last);
}
void ts4_textvec_fill_insert_88177EC8(Q5f1hTextVec *self, Q5f1hText *pos, u32 n, const Q5f1hText *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1hText x_copy;
            u32 elems_after;
            Q5f1hText *old_finish;
            ts4_assign_formatted_text(&x_copy, x->first);
            elems_after = self->last - pos;
            old_finish = self->last;
            if (elems_after > n) {
                q5f1h_text_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1h_text_copy_backward(pos, old_finish - n, old_finish);
                ts4_string_fill_range_88178080(pos, pos + n, &x_copy);
            } else {
                q5f1h_text_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1h_text_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                ts4_string_fill_range_88178080(pos, old_finish, &x_copy);
            }
            ts4_destroy_owned_object(x_copy.first);
        } else {
            ts4_vector_realloc_insert_881617C8(self, pos, x, n, 0);
        }
    }
}
