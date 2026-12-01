/* cont r10: 0x88178080 std::fill over an array of STLport byte strings: every element is assigned
   the given string (operator=, with assign and erase inlined; append stays a call). */
typedef unsigned int u32;
typedef struct Q5sContSfString { char *first; char *last; char *capacity; } Q5sContSfString;

#ifdef _MSC_VER
#define Q5S_CONT_SF_INLINE static __forceinline
#else
#define Q5S_CONT_SF_INLINE static inline
#endif

void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */
Q5sContSfString *ts4_string_append_range_8816C930(Q5sContSfString *self, const char *from, const char *to);

Q5S_CONT_SF_INLINE void q5s_cont_sf_move(char *dst, const char *src, u32 n)
{
    if (n)
        fn_88562DC0(dst, src, n);
}

Q5S_CONT_SF_INLINE void q5s_cont_sf_erase(Q5sContSfString *self, char *first, char *last)
{
    if (first != last) {
        q5s_cont_sf_move(first, last, (u32)(self->last - last) + 1);
        self->last = first + (self->last - last);
    }
}

Q5S_CONT_SF_INLINE void q5s_cont_sf_assign(Q5sContSfString *self, const Q5sContSfString *other)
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
            q5s_cont_sf_erase(self, cur, self->last);
        else
            ts4_string_append_range_8816C930(self, from, to);
    }
}

void ts4_string_fill_range_88178080(Q5sContSfString *first, Q5sContSfString *last, const Q5sContSfString *value)
{
    for (; first != last; ++first)
        q5s_cont_sf_assign(first, value);
}
