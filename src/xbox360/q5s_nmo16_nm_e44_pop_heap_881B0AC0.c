/* 0x881B0AC0 heap pop step (the std::_Pop_heap shape) over 0x2C-byte entries: copies the top entry to *dest
 * member by member, then re-adjusts the heap from hole 0 over (last - first) entries with the by-value entry and
 * comparator object via ts4_e44_adjust_heap_881B1150 (q5s_nmo16_nm_e44_adjust_heap_881B1150.c).
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo16E44;
typedef struct Q5sNmo16E44Pred { u8 unused; } Q5sNmo16E44Pred;
void ts4_e44_adjust_heap_881B1150(Q5sNmo16E44 *first, int hole, int bottom, Q5sNmo16E44 val,
                                  Q5sNmo16E44Pred pred);
static __inline void q5s_nmo16_e44_copy(Q5sNmo16E44 *d, const Q5sNmo16E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
void ts4_e44_pop_heap_881B0AC0(Q5sNmo16E44 *first, Q5sNmo16E44 *last, Q5sNmo16E44 *dest, Q5sNmo16E44 val,
                               Q5sNmo16E44Pred pred)
{
    q5s_nmo16_e44_copy(dest, first);
    ts4_e44_adjust_heap_881B1150(first, 0, last - first, val, pred);
}
