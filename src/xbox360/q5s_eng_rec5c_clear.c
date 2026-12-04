/*
 * q5s_eng_rec5c_clear: 0x881AB108 is vector<Rec5C>::clear written as erase(end, end) -> last = copy(last, last, first)
 * (the count is (last - last) / 0x5C, so the loop never runs, but the code is kept). Each element copy assigns the
 * 0x3C-byte head through its out-of-line operator= (0x881AA740, called with dst, src), then the words at
 * +0x3C..+0x54 and the byte at +0x58. No destroy call follows (trivial element dtor).
 * The copy helper has to be __forceinline (plain __inline stays a separate call under LTCG here).
 * MATCH (LTCG, pool primer context; the 0x881AA740 source fk3_000.c does not link in a check and is not needed).
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Ts4Rec5C {
    unsigned int head[15];                       /* +0x00 copied by 0x881AA740 */
    unsigned int w3c, w40, w44, w48, w4c, w50, w54;
    unsigned char b58;                           /* +0x58 */
} Ts4Rec5C;
typedef struct Ts4Rec5CVec {
    Ts4Rec5C *first;
    Ts4Rec5C *last;
} Ts4Rec5CVec;

void ts4_loop_get_u32_off0_881AA740(Ts4Rec5C *dst, const Ts4Rec5C *src);

static __forceinline Ts4Rec5C *rec5c_copy(const Ts4Rec5C *first, const Ts4Rec5C *last, Ts4Rec5C *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first) {
        ts4_loop_get_u32_off0_881AA740(dest, first);
        dest->w3c = first->w3c;
        dest->w40 = first->w40;
        dest->w44 = first->w44;
        dest->w48 = first->w48;
        dest->w4c = first->w4c;
        dest->w50 = first->w50;
        dest->w54 = first->w54;
        dest->b58 = first->b58;
    }
    return dest;
}

void ts4_rec5c_vec_clear_881AB108(Ts4Rec5CVec *v)
{
    v->last = rec5c_copy(v->last, v->last, v->first);
}
