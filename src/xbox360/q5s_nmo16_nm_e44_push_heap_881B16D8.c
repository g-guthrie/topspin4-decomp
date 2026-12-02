/* 0x881B16D8 heap sift-up (the std::_Push_heap shape) over 0x2C-byte entries using the out-of-line predicate
 * ts4_if_get_u32_offc_881B04C0 (multi-key compare of +0xC, +4 byte, +0x10, +0x14; its result is used as a bool):
 * while the hole is above `top` and pred(parent, val) holds, the parent moves down; the by-value entry (r6..r10)
 * then fills the hole. The trailing by-value comparator object is unused here. Entries are copied member by member (the byte at +4 with lbz/stb).
 * The predicate is declared with a word return to stay compatible with its ts4_word definition in fk5_000.c.
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo16E44;
typedef struct Q5sNmo16E44Pred { u8 unused; } Q5sNmo16E44Pred; /* empty comparator object passed by value */
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo16E44 *a, const Q5sNmo16E44 *b);
static __inline void q5s_nmo16_e44_copy(Q5sNmo16E44 *d, const Q5sNmo16E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
void ts4_e44_push_heap_881B16D8(Q5sNmo16E44 *first, int hole, int top, Q5sNmo16E44 val, Q5sNmo16E44Pred pred)
{
    int idx;
    (void)pred;
    for (idx = (hole - 1) / 2; hole > top && (u8)ts4_if_get_u32_offc_881B04C0(&first[idx], &val);
         idx = (hole - 1) / 2) {
        q5s_nmo16_e44_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    q5s_nmo16_e44_copy(&first[hole], &val);
}
