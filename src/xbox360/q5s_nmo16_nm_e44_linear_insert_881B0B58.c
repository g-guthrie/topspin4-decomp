/* 0x881B0B58 unguarded linear insert (the std::_Unguarded_linear_insert shape) over 0x2C-byte entries with an
 * empty predicate object passed by value (1-byte struct, unused); the comparison is the out-of-line
 * ts4_if_get_u32_offc_881B04C0(&val, next), truncated to u8. Same E44 layout as
 * q5s_nmo16_nm_e44_push_heap_881B16D8.c. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08 */
} Q5sNmo16E44;
typedef struct Q5sNmo16E44Pred { u8 unused; } Q5sNmo16E44Pred;
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo16E44 *a, const Q5sNmo16E44 *b);
static __inline void q5s_nmo16_e44_copy(Q5sNmo16E44 *d, const Q5sNmo16E44 *s)
{
    d->f0 = s->f0; d->b4 = s->b4;
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3]; d->w[4] = s->w[4];
    d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7]; d->w[8] = s->w[8];
}
void ts4_e44_linear_insert_881B0B58(Q5sNmo16E44 *last, Q5sNmo16E44 val, Q5sNmo16E44Pred pred)
{
    Q5sNmo16E44 *next = last;
    (void)pred;
    for (--next; (u8)ts4_if_get_u32_offc_881B04C0(&val, next); --next) {
        q5s_nmo16_e44_copy(last, next);
        last = next;
    }
    q5s_nmo16_e44_copy(last, &val);
}
