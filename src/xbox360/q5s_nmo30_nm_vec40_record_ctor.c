/* q5s nmo30: 0x887BA2C8, constructor of the 0x40-byte record whose destructor is fn_887BA228
 * (q5s_nmo29_nm_vec40_record_dtor.c): zeroes +4 and the 0x38-byte item vector at +8, builds the two
 * pooled strings at +0x14/+0x20, clears the reference at +0x2c and the 12-byte vector at +0x30, then
 * resizes the items to the source vector's size with a default temporary (fn_881C5F68 returns the
 * temporary, which is passed on as the fill value) and assigns the elements one by one. Finally
 * stores the id (+4), zero (+0) and the valid flag (+0x3c).
 * Shape: the item vector is zeroed through an inline init helper taking &r->items; storing the
 * three words directly gives the r30/r31 swap between the record and the vector pointer. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30RcE38 { u8 body[0x38]; } Q5sNmo30RcE38;
typedef struct Q5sNmo30RcV38 { Q5sNmo30RcE38 *begin; Q5sNmo30RcE38 *end; Q5sNmo30RcE38 *cap; } Q5sNmo30RcV38;
typedef struct Q5sNmo30RcStr { void *p; u32 n; } Q5sNmo30RcStr;
typedef struct Q5sNmo30RcRec {
    u32 f00, f04;
    Q5sNmo30RcV38 items;    /* 0x08 */
    Q5sNmo30RcStr s14;      /* 0x14 */
    u32 f1c;
    Q5sNmo30RcStr s20;      /* 0x20 */
    u32 f28;
    void *ref;              /* 0x2c */
    void *v30[3];           /* 0x30 */
    u8 flag;                /* 0x3c */
} Q5sNmo30RcRec;
extern void ts4_pool_str8_ctor_8816D1A8(Q5sNmo30RcStr *s);
extern Q5sNmo30RcE38 *fn_881C5F68(Q5sNmo30RcE38 *e);
extern void ts4_call_seq_fn_881B19A0_881C6008(Q5sNmo30RcE38 *e);
extern void ts4_vec38_erase_882140F0(Q5sNmo30RcV38 *v, Q5sNmo30RcE38 *first, Q5sNmo30RcE38 *last);
extern void fn_88215DC8(Q5sNmo30RcV38 *v, Q5sNmo30RcE38 *where, u32 n, Q5sNmo30RcE38 *val);
extern void ts4_xvariant_assign_881C6168(Q5sNmo30RcE38 *dst, Q5sNmo30RcE38 *src);

static void q5s_nmo30_rc_vinit(Q5sNmo30RcV38 *v)
{
    v->begin = 0;
    v->end = 0;
    v->cap = 0;
}
static void q5s_nmo30_rc_resize(Q5sNmo30RcV38 *v, u32 n, Q5sNmo30RcE38 *val)
{
    if (n < (u32)(v->end - v->begin))
        ts4_vec38_erase_882140F0(v, v->begin + n, v->end);
    else
        fn_88215DC8(v, v->end, n - (v->end - v->begin), val);
}

Q5sNmo30RcRec *ts4_vec40_record_ctor_887BA2C8(Q5sNmo30RcRec *r, u32 a, Q5sNmo30RcV38 *src)
{
    r->f04 = 0;
    q5s_nmo30_rc_vinit(&r->items);
    ts4_pool_str8_ctor_8816D1A8(&r->s14);
    ts4_pool_str8_ctor_8816D1A8(&r->s20);
    r->ref = 0;
    r->v30[0] = 0;
    r->v30[1] = 0;
    r->v30[2] = 0;
    {
        u32 n = src->end - src->begin;
        Q5sNmo30RcE38 tmp;
        q5s_nmo30_rc_resize(&r->items, n, fn_881C5F68(&tmp));
        ts4_call_seq_fn_881B19A0_881C6008(&tmp);
    }
    {
        Q5sNmo30RcE38 *s = src->begin;
        Q5sNmo30RcE38 *d = r->items.begin;
        int c;
        for (c = src->end - s; c > 0; c--) {
            ts4_xvariant_assign_881C6168(d, s);
            s++;
            d++;
        }
    }
    r->f04 = a;
    r->f00 = 0;
    r->flag = 1;
    return r;
}
