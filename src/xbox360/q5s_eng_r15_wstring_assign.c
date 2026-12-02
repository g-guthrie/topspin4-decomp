/* eng r15: wide string assignment (STLport basic_string<u16>::operator= / _M_assign(first, last)). */
typedef unsigned short u16;
typedef struct Q5sEngWsaStr { u16 *start; u16 *finish; u16 *end_of_storage; } Q5sEngWsaStr;
u16 *ts4_wvec_erase_881AB3A0(Q5sEngWsaStr *v, u16 *first, u16 *last);
Q5sEngWsaStr *ts4_wstring_append_range_881AC518(Q5sEngWsaStr *self, const u16 *from, const u16 *to);

/* _M_assign(f, l): overwrite in place, then erase the tail or append the rest. */
static __inline void q5s_eng_wsa_assign(Q5sEngWsaStr *self, const u16 *f, const u16 *l)
{
    {
        u16 *cur = self->start;
        while (f != l && cur != self->finish) {
            *cur = *f;
            ++f;
            ++cur;
        }
        if (f == l)
            ts4_wvec_erase_881AB3A0(self, cur, self->finish);
        else
            ts4_wstring_append_range_881AC518(self, f, l);
    }
}

/* 0x881AAE70 */
Q5sEngWsaStr *ts4_wstring_assign_881AAE70(Q5sEngWsaStr *self, const Q5sEngWsaStr *s)
{
    if (s != self)
        q5s_eng_wsa_assign(self, s->start, s->finish);
    return self;
}
