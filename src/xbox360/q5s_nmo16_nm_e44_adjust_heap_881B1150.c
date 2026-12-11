/* 0x881B1150 heap adjust (the std::_Adjust_heap shape) over 0x2C-byte entries using the out-of-line predicate
 * ts4_if_get_u32_offc_881B04C0: the hole walks down to the child chosen by pred(right, left), takes the lone last
 * child when idx == bottom, then calls the push step ts4_e44_push_heap_881B16D8 (q5s_nmo16_nm_e44_push_heap_881B16D8.c)
 * with the by-value entry and the by-value (empty, one-byte) comparator object, which is why the tail copies a word
 * and a byte of stack arguments. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo16E44;
typedef struct Q5sNmo16E44Pred { u8 unused; } Q5sNmo16E44Pred;
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo16E44 *a, const Q5sNmo16E44 *b);
void ts4_e44_push_heap_881B16D8(Q5sNmo16E44 *first, int hole, int top, Q5sNmo16E44 val, Q5sNmo16E44Pred pred);
static __inline void q5s_nmo16_e44_copy(Q5sNmo16E44 *d, const Q5sNmo16E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
void ts4_e44_adjust_heap_881B1150(Q5sNmo16E44 *first, int hole, int bottom, Q5sNmo16E44 val, Q5sNmo16E44Pred pred)
{
    int top = hole;
    int idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if ((u8)ts4_if_get_u32_offc_881B04C0(&first[idx], &first[idx - 1])) --idx;
        q5s_nmo16_e44_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    if (idx == bottom) {
        q5s_nmo16_e44_copy(&first[hole], &first[idx - 1]);
        hole = idx - 1;
    }
    ts4_e44_push_heap_881B16D8(first, hole, top, val, pred);
}
