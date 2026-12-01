/* cont r10: STLport string::rfind(char) (LTCG route, /Oc). */
typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Ts4RevCharIt {
    char *cur;
    Ts4RevCharIt(char *p) : cur(p) {}
    Ts4RevCharIt(const Ts4RevCharIt &o) : cur(o.cur) {}
};
extern "C" Ts4RevCharIt ts4_rev_char_find_8816B2C8(Ts4RevCharIt first, Ts4RevCharIt last, char c);

static __inline const u32 &q5s_cont_rfind_min(const u32 &a, const u32 &b) { return b < a ? b : a; }

struct Q5sContRfindString {
    char *first;
    char *last;
    char *capacity;
    char *begin() const { return first; }
    char *end() const { return last; }
    u32 size() const { return (u32)(last - first); }
    __forceinline u32 rfind(char c, u32 pos) const
    {
        const u32 len = size();
        if (len < 1)
            return (u32)-1;
        {
            char *l = begin() + q5s_cont_rfind_min(len - 1, pos) + 1;
            Ts4RevCharIt r = ts4_rev_char_find_8816B2C8(Ts4RevCharIt(l), Ts4RevCharIt(begin()), c);
            return r.cur != begin() ? (u32)((r.cur - 1) - begin()) : (u32)-1;
        }
    }
};

/* 0x88162BB8: index of the last occurrence of c, or -1. */
extern "C" u32 ts4_string_rfind_char_88162BB8(const Q5sContRfindString *s, char c)
{
    return s->rfind(c, (u32)-1);
}
