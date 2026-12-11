/* Swing_DLL.xex 0x881864B8: STLport vector<{tag, 12-byte byte string, extra}>::operator= (cont, 0x14-byte
 * elements). Reallocate+copy when the source is larger than the capacity, else assign the live part and
 * construct the rest; returns self.
 * Clone of q5f1g_cont_rec60_vector_assign.c with a member-wise element assignment. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5f1iText { char *first; char *last; char *capacity; } Q5f1iText;
typedef struct Q5f1iTagText { u32 tag; Q5f1iText text; u32 extra; } Q5f1iTagText;
typedef struct Q5f1iTagTextVector { Q5f1iTagText *first; Q5f1iTagText *last; Q5f1iTagText *end; } Q5f1iTagTextVector;
Q5f1iTagText *ts4_if_call_seq_u32_lbl_88D45B38_8817F480(Q5f1iTagText **alloc, u32 n);
Q5f1iTagText *ts4_uninit_copy_text_88185E50(const Q5f1iTagText *first, const Q5f1iTagText *last, Q5f1iTagText *dest);
void ts4_loop_call_seq_u32_0x4_88181670(Q5f1iTagText *first, Q5f1iTagText *last);
Q5f1iText *ts4_string_assign_string_88150600(Q5f1iText *self, const Q5f1iText *other);
void ts4_destroy_owned_object(void *p);

static __forceinline Q5f1iTagText *q5f1i_tagtext_copy(const Q5f1iTagText *first, const Q5f1iTagText *last, Q5f1iTagText *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        dest->tag = first->tag;
        ts4_string_assign_string_88150600(&dest->text, &first->text);
        dest->extra = first->extra;
        ++first; ++dest;
    }
    return dest;
}
static __forceinline u32 q5f1i_tagtext_size(const Q5f1iTagTextVector *v) { return v->last - v->first; }
static __forceinline Q5f1iTagText *q5f1i_tagtext_allocate_and_copy(Q5f1iTagTextVector *v, u32 n, const Q5f1iTagText *first, const Q5f1iTagText *last)
{
    Q5f1iTagText *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_8817F480(&v->end, n) : 0;
    ts4_uninit_copy_text_88185E50(first, last, r);
    return r;
}

Q5f1iTagTextVector *ts4_vector_tagtext_assign_881864B8(Q5f1iTagTextVector *v, const Q5f1iTagTextVector *x)
{
    if (x != v) {
        u32 xlen = q5f1i_tagtext_size(x);
        if (xlen > (u32)(v->end - v->first)) {
            Q5f1iTagText *tmp = q5f1i_tagtext_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_loop_call_seq_u32_0x4_88181670(v->first, v->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5f1i_tagtext_size(v) >= xlen) {
            Q5f1iTagText *i = q5f1i_tagtext_copy(x->first, x->last, v->first);
            ts4_loop_call_seq_u32_0x4_88181670(i, v->last);
        } else {
            q5f1i_tagtext_copy(x->first, x->first + q5f1i_tagtext_size(v), v->first);
            ts4_uninit_copy_text_88185E50(x->first + q5f1i_tagtext_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
