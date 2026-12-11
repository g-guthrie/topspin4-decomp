/* 0x881BBA48: vector<36-byte record>::_Insert_n(where, count, val).
 * count 0 does nothing; if the unused capacity is too small the out-of-line reallocating insert
 * (ts4_vector_realloc_insert_881BC2F8) takes over. Otherwise a temporary copy of *val is made, and either
 * the tail is copy-constructed past the end, the hole shifted with a counted copy_backward and filled
 * (spare tail longer than count), or the new copies are constructed off the end, the old tail moved behind
 * them and the old range filled. The temporary's u32 vector is freed at the end.
 * Route: LTCG, /Oc. The first uninitialized copy targets v->last (not the cached old end), which puts the
 * source-pointer copy ahead of the loop test. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo18InU32Vec { u32 *begin, *end, *cap; } Q5sNmo18InU32Vec;
typedef struct Q5sNmo18InRec { u8 a, b, c; u32 d, e, f, g, h; Q5sNmo18InU32Vec v; } Q5sNmo18InRec;
typedef struct Q5sNmo18InVec { Q5sNmo18InRec *first, *last, *end; } Q5sNmo18InVec;

void fn_881BC130(Q5sNmo18InRec *dst, const Q5sNmo18InRec *src);
void ts4_call_seq_u8_off0_881BD0F0(Q5sNmo18InRec *dst, const Q5sNmo18InRec *src);
void ts4_fill_range_rec_881BD068(Q5sNmo18InRec *first, Q5sNmo18InRec *last, const Q5sNmo18InRec *val);
void ts4_destroy_owned_object(void *p);
void ts4_vector_realloc_insert_881BC2F8(Q5sNmo18InVec *v, Q5sNmo18InRec *where, const Q5sNmo18InRec *val, u32 count);

static __inline void q5s_nmo18_in_construct(Q5sNmo18InRec *p, const Q5sNmo18InRec *val)
{
    if (p)
        fn_881BC130(p, val);
}
static __inline void q5s_nmo18_in_ucopy(Q5sNmo18InRec *first, Q5sNmo18InRec *last, Q5sNmo18InRec *dst)
{
    for (; first != last; ++first, ++dst)
        q5s_nmo18_in_construct(dst, first);
}
static __inline void q5s_nmo18_in_ufill(Q5sNmo18InRec *p, u32 n, const Q5sNmo18InRec *val)
{
    for (; n != 0; --n, ++p)
        q5s_nmo18_in_construct(p, val);
}
static __inline void q5s_nmo18_in_copy_backward(Q5sNmo18InRec *first, Q5sNmo18InRec *last, Q5sNmo18InRec *dst)
{
    int n;
    for (n = last - first; n > 0; --n)
        ts4_call_seq_u8_off0_881BD0F0(--dst, --last);
}
static __inline void q5s_nmo18_in_dtor(Q5sNmo18InRec *p)
{
    if (p->v.begin)
        ts4_destroy_owned_object(p->v.begin);
}

void ts4_rec36_insert_n_881BBA48(Q5sNmo18InVec *v, Q5sNmo18InRec *where, u32 count, const Q5sNmo18InRec *val)
{
    if (count == 0)
        return;
    if ((u32)(v->end - v->last) >= count) {
        Q5sNmo18InRec tmp;
        Q5sNmo18InRec *oldlast;
        fn_881BC130(&tmp, val);
        oldlast = v->last;
        if ((u32)(oldlast - where) > count) {
            q5s_nmo18_in_ucopy(oldlast - count, oldlast, v->last);
            v->last += count;
            q5s_nmo18_in_copy_backward(where, oldlast - count, oldlast);
            ts4_fill_range_rec_881BD068(where, where + count, &tmp);
        } else {
            u32 n = oldlast - where;
            q5s_nmo18_in_ufill(oldlast, count - n, &tmp);
            v->last += count - n;
            q5s_nmo18_in_ucopy(where, oldlast, v->last);
            v->last += n;
            ts4_fill_range_rec_881BD068(where, oldlast, &tmp);
        }
        q5s_nmo18_in_dtor(&tmp);
    } else {
        ts4_vector_realloc_insert_881BC2F8(v, where, val, count);
    }
}
