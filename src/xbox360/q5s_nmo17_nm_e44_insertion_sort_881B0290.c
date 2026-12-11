/* 0x881B0290 insertion sort (the VC9 std::_Insertion_sort1 shape) over 0x2C-byte entries with the out-of-line
 * predicate ts4_if_get_u32_offc_881B04C0: each entry is block-copied (memcpy) into a stack value; if it beats the
 * first entry the range is shifted up by one (force-inlined copy_backward) and the value stored at the front, else
 * the unguarded linear insert ts4_e44_linear_insert_881B0B58 gets the entry re-read from memory (not the copy).
 * Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo17E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo17E44;
typedef struct Q5sNmo17E44Pred { u8 unused; } Q5sNmo17E44Pred;
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo17E44 *a, const Q5sNmo17E44 *b);
void ts4_e44_linear_insert_881B0B58(Q5sNmo17E44 *last, Q5sNmo17E44 val, Q5sNmo17E44Pred pred);
static __inline void q5s_nmo17_e44_copy(Q5sNmo17E44 *d, const Q5sNmo17E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
static __forceinline Q5sNmo17E44 *q5s_nmo17_e44_copy_backward(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44 *dest)
{
    int n;
    for (n = last - first; n > 0; --n)
        q5s_nmo17_e44_copy(--dest, --last);
    return dest;
}
void ts4_e44_insertion_sort_881B0290(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred)
{
    Q5sNmo17E44 *next;
    if (first == last) return;
    for (next = first; ++next != last; ) {
        Q5sNmo17E44 *next1 = next;
        Q5sNmo17E44 val = *next;
        if ((u8)ts4_if_get_u32_offc_881B04C0(&val, first)) {
            q5s_nmo17_e44_copy_backward(first, next, ++next1);
            q5s_nmo17_e44_copy(first, &val);
        } else {
            ts4_e44_linear_insert_881B0B58(next1, *next, pred);
        }
    }
}
