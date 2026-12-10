/* nearmiss: 34 off (perm best 33), all register/order: (1) self/pos saved registers swapped (target self r30,
 * pos r29) - 29 of the lines; (2) `self->last += n` add operands (target add r9,n20,last); (3) ufill call
 * argument setup order (target mr r4 before addi r3).
 * Swing_DLL.xex 0x88180348: std::vector<{tag, 12-byte string, extra}>::_M_fill_insert (STLport shape), 0x14-byte
 * element. Supersedes the C++ draft q5f1h_cont_text20vec_fill_insert_88180348_nearmiss.cpp (48 off).
 * What fixed the earlier blockers: plain C with member-wise helpers gives the +0x10-biased copy_backward cursors;
 * the string assign 0x88150600 visible as a COMDAT inline keeps x_copy's tag/extra in registers; constructing
 * through a nested {text, extra} helper removes the `addi r11,p,0x10; subi r3,r11,0xc` remnant from the
 * uninitialized fill while the flat assign keeps it in both fills (as the target has it).
 * Tried without effect on the rest: uninit-copy argument spellings (8), decl order, named fill cursor, C++ member
 * function, aux inline wrapper, sub-struct base at offset 0, dead pads. `{ Q5f1iItem **lp = &self->last; *lp = *lp
 * + n; }` fixes (1) and (2) but replaces self by lp = self+4 in r30 (22 off, size 0x200). */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1I_NOALIAS __declspec(noalias)
#define Q5F1I_COMDAT __inline
#else
#define Q5F1I_NOALIAS
#define Q5F1I_COMDAT static inline
#define __forceinline inline
#endif
typedef struct Q5f1iText { char *first; char *last; char *capacity; } Q5f1iText;
typedef struct Q5f1iRest { Q5f1iText text; u32 extra; } Q5f1iRest;
typedef struct Q5f1iItem { u32 tag; Q5f1iRest r; } Q5f1iItem;
typedef struct Q5f1iItemVec { Q5f1iItem *first; Q5f1iItem *last; Q5f1iItem *end; } Q5f1iItemVec;
Q5F1I_NOALIAS void ts4_assign_formatted_text(Q5f1iText *dst, const char *text);
void ts4_if_call_seq_u32_off4_881505A8(Q5f1iText *self, char *first, char *last);
Q5f1iText *ts4_string_append_range_8816C930(Q5f1iText *self, const char *from, const char *to);
Q5F1I_COMDAT Q5f1iText *ts4_string_assign_string_88150600(Q5f1iText *self, const Q5f1iText *other)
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
            ts4_if_call_seq_u32_off4_881505A8(self, cur, self->last);
        else
            ts4_string_append_range_8816C930(self, from, to);
    }
    return self;
}
void ts4_destroy_owned_object(void *p);
void ts4_vector_realloc_insert_88182420(Q5f1iItemVec *v, Q5f1iItem *where, const Q5f1iItem *val, u32 n);
Q5f1iItem *ts4_uninit_copy_text_88185E50(const Q5f1iItem *first, const Q5f1iItem *last, Q5f1iItem *dest);

static __forceinline void q5f1i_rest_construct(Q5f1iRest *d, const Q5f1iRest *s)
{
    ts4_assign_formatted_text(&d->text, s->text.first);
    d->extra = s->extra;
}
static __forceinline void q5f1i_rest_assign(Q5f1iRest *d, const Q5f1iRest *s)
{
    ts4_string_assign_string_88150600(&d->text, &s->text);
    d->extra = s->extra;
}
static __forceinline void q5f1i_item_construct(Q5f1iItem *d, const Q5f1iItem *s)
{
    d->tag = s->tag;
    q5f1i_rest_construct(&d->r, &s->r);
}
static __forceinline void q5f1i_item_assign(Q5f1iItem *d, const Q5f1iItem *s)
{
    d->tag = s->tag;
    ts4_string_assign_string_88150600(&d->r.text, &s->r.text);
    d->r.extra = s->r.extra;
}
static __forceinline void q5f1i_item_destroy(Q5f1iItem *d)
{
    if (d->r.text.first != d->r.text.last) *d->r.text.first = 0;
    ts4_destroy_owned_object(d->r.text.first);
}
static __forceinline void q5f1i_ufill_n(Q5f1iItem *dest, u32 n, const Q5f1iItem *val)
{
    for (; n; --n, ++dest)
        if (dest) q5f1i_item_construct(dest, val);
}
static __forceinline void q5f1i_copy_backward(Q5f1iItem *first, Q5f1iItem *last, Q5f1iItem *result)
{
    int n;
    for (n = last - first; n > 0; --n) { --result; --last; q5f1i_item_assign(result, last); }
}
static __forceinline void q5f1i_fill(Q5f1iItem *first, Q5f1iItem *last, const Q5f1iItem *val)
{
    for (; first != last; ++first) q5f1i_item_assign(first, val);
}
void ts4_text20vec_fill_insert_88180348(Q5f1iItemVec *self, Q5f1iItem *pos, u32 n, const Q5f1iItem *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1iItem x_copy;
            u32 elems_after;
            Q5f1iItem *old_finish;
            q5f1i_item_construct(&x_copy, x);
            elems_after = self->last - pos;
            old_finish = self->last;
            if (elems_after > n) {
                ts4_uninit_copy_text_88185E50(self->last - n, self->last, self->last);
                self->last += n;
                q5f1i_copy_backward(pos, old_finish - n, old_finish);
                q5f1i_fill(pos, pos + n, &x_copy);
            } else {
                q5f1i_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                ts4_uninit_copy_text_88185E50(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1i_fill(pos, old_finish, &x_copy);
            }
            q5f1i_item_destroy(&x_copy);
        } else {
            ts4_vector_realloc_insert_88182420(self, pos, x, n);
        }
    }
}
