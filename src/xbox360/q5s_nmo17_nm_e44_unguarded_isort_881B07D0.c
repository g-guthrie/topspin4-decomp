/* 0x881B07D0 unguarded insertion sort (the STLport __unguarded_insertion_sort_aux shape) over 0x2C-byte entries:
 * every entry from first to last goes through the force-inlined unguarded linear insert (same body as
 * ts4_e44_linear_insert_881B0B58) with the out-of-line predicate ts4_if_get_u32_offc_881B04C0.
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
static __inline void q5s_nmo17_e44_copy(Q5sNmo17E44 *d, const Q5sNmo17E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
static __forceinline void q5s_nmo17_e44_linear_insert(Q5sNmo17E44 *last, Q5sNmo17E44 val, Q5sNmo17E44Pred pred)
{
    Q5sNmo17E44 *next = last;
    (void)pred;
    for (--next; (u8)ts4_if_get_u32_offc_881B04C0(&val, next); --next) {
        q5s_nmo17_e44_copy(last, next);
        last = next;
    }
    q5s_nmo17_e44_copy(last, &val);
}
void ts4_e44_unguarded_insertion_sort_881B07D0(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred)
{
    Q5sNmo17E44 *i;
    for (i = first; i != last; ++i)
        q5s_nmo17_e44_linear_insert(i, *i, pred);
}
