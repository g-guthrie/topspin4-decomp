/* nearmiss: 48 diff lines, ~6 real + shift (perm best 48); ufill addi pair and copy_backward src pointer not rebased (lwzu vs target biased subi form) */
/* Swing_DLL.xex 0x88180348: std::vector<{u32, string, u32}>::_M_fill_insert (STLport shape), 20-byte element. */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int size_t;
#else
typedef __SIZE_TYPE__ size_t;
#endif
#ifdef _MSC_VER
#define Q5F1H_NOALIAS __declspec(noalias)
#else
#define Q5F1H_NOALIAS
#define __forceinline inline
#endif
extern "C" Q5F1H_NOALIAS void ts4_assign_formatted_text(void *dst, const char *text);
typedef struct ContString { char *first; char *last; char *capacity; } ContString;
extern "C" void ts4_if_call_seq_u32_off4_881505A8(ContString *self, char *first, char *last);
extern "C" ContString *ts4_string_append_range_8816C930(ContString *self, const char *from, const char *to);
extern "C" __declspec(noinline) ContString *ts4_string_assign_string_88150600(ContString *self, const ContString *other)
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

extern "C" void ts4_destroy_owned_object(void *p);

struct Q5f1hStr {
    char *text; char *last; char *end;
    __forceinline Q5f1hStr(const Q5f1hStr &o) { ts4_assign_formatted_text(this, o.text); }
    __forceinline Q5f1hStr &operator=(const Q5f1hStr &o) { ts4_string_assign_string_88150600((ContString *)this, (const ContString *)&o); return *this; }
    __forceinline ~Q5f1hStr() { if (text != last) *text = 0; ts4_destroy_owned_object(text); }
};
struct Q5f1hWord {
    u32 v;
    __forceinline Q5f1hWord &operator=(const Q5f1hWord &o) { v = o.v; return *this; }
};
struct Q5f1hItem {
    u32 a; Q5f1hStr s; Q5f1hWord e;
    __forceinline Q5f1hItem(const Q5f1hItem &o) : a(o.a), s(o.s), e(o.e) {}
};
struct Q5f1hVec { Q5f1hItem *first; Q5f1hItem *last; Q5f1hItem *end; };
extern "C" void ts4_vector_realloc_insert_88182420(Q5f1hVec *v, Q5f1hItem *where, const Q5f1hItem *val, u32 n);
extern "C" Q5f1hItem *ts4_uninit_copy_text_88185E50(const Q5f1hItem *first, const Q5f1hItem *last, Q5f1hItem *dest);
inline void *operator new(size_t, void *p) { return p; }

static __forceinline void q5f1h_ufill_n(Q5f1hItem *dest, u32 n, const Q5f1hItem &val)
{
    for (; n; --n, ++dest)
        if (dest) new (dest) Q5f1hItem(val);
}
static __forceinline void q5f1h_copy_backward(Q5f1hItem *first, Q5f1hItem *last, Q5f1hItem *result)
{
    int n;
    for (n = last - first; n > 0; --n) *--result = *--last;
}
static __forceinline void q5f1h_fill(Q5f1hItem *first, Q5f1hItem *last, const Q5f1hItem &val)
{
    for (; first != last; ++first) *first = val;
}
extern "C" void ts4_text20vec_fill_insert_88180348(Q5f1hVec *self, Q5f1hItem *pos, u32 n, const Q5f1hItem *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            const Q5f1hItem x_copy(*x);
            const u32 elems_after = self->last - pos;
            Q5f1hItem *old_finish = self->last;
            if (elems_after > n) {
                ts4_uninit_copy_text_88185E50(self->last - n, self->last, self->last);
                self->last += n;
                q5f1h_copy_backward(pos, old_finish - n, old_finish);
                q5f1h_fill(pos, pos + n, x_copy);
            } else {
                q5f1h_ufill_n(old_finish, n - elems_after, x_copy);
                self->last += n - elems_after;
                ts4_uninit_copy_text_88185E50(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1h_fill(pos, old_finish, x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88182420(self, pos, x, n);
        }
    }
}
