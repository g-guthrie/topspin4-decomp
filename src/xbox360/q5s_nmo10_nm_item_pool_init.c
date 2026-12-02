/* Swing_DLL.xex 0x8826AE38-0x8826AF44 and 0x8826B188-0x8826B294: item-pool init(n) for 0x2ac-
 * and 0xac-byte items: inline counted array new (ts4_node_dispatch_with_target_88613268 on
 * lbl_88D45B38, count word + per-item ctor fn_886A7AC8 / fn_886B12D0), store buf/buf_end,
 * resize the item-pointer vector to n (inline erase via the fn_88562DC0 copy idiom, else the
 * u32 fill-insert with a zero value), set cur = first and point slot i at item i.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. The slot loop must be written
 * `*p++ = self->buf + i;`: indexing p[i] = &self->buf[i] swaps the this/n registers.
 * Sibling of ts4_rec3c_pool_init_8826AD10 (q5s_eng_r10_rec3c_pool_init.c).
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct { char b[0xac]; } Q5sNmo10PiItem;
typedef struct {
    Q5sNmo10PiItem **first; Q5sNmo10PiItem **last; Q5sNmo10PiItem **cap;
    Q5sNmo10PiItem *buf; Q5sNmo10PiItem *buf_end; Q5sNmo10PiItem **cur;
} Q5sNmo10PiPool;
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void fn_886B12D0(Q5sNmo10PiItem *p);
extern void ts4_u32vec_fill_insert_8826B928(void *v, Q5sNmo10PiItem **where, u32 n, Q5sNmo10PiItem *const *val);
extern void *fn_88562DC0(void *d, const void *s, u32 n);
typedef struct { char b[0x2ac]; } Q5sNmo10PjItem;
typedef struct {
    Q5sNmo10PjItem **first; Q5sNmo10PjItem **last; Q5sNmo10PjItem **cap;
    Q5sNmo10PjItem *buf; Q5sNmo10PjItem *buf_end; Q5sNmo10PjItem **cur;
} Q5sNmo10PjPool;
extern void fn_886A7AC8(Q5sNmo10PjItem *p);
extern void ts4_u32vec_fill_insert_88281CA8(void *v, Q5sNmo10PjItem **where, u32 n, Q5sNmo10PjItem *const *val);
static __forceinline Q5sNmo10PiItem **q5s_nmo10_pi_copy(Q5sNmo10PiItem **first, Q5sNmo10PiItem **last, Q5sNmo10PiItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sNmo10PiItem **)fn_88562DC0(dest, first, n);
        return (Q5sNmo10PiItem **)((char *)dest + n);
    }
}
static __forceinline Q5sNmo10PiItem *q5s_nmo10_pi_new(int n)
{
    u32 *raw = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * sizeof(Q5sNmo10PiItem) + 4, 4, 0, 2);
    if (raw != 0) {
        Q5sNmo10PiItem *q = (Q5sNmo10PiItem *)(raw + 1);
        Q5sNmo10PiItem *c = q;
        int i;
        *raw = n;
        for (i = n - 1; i >= 0; i--) {
            fn_886B12D0(c);
            c++;
        }
        return q;
    }
    return 0;
}
static __forceinline void q5s_nmo10_pi_resize(Q5sNmo10PiPool *v, u32 n)
{
    Q5sNmo10PiItem *val = 0;
    u32 size = (u32)(v->last - v->first);
    if (n < size)
        v->last = q5s_nmo10_pi_copy(v->last, v->last, v->first + n);
    else
        ts4_u32vec_fill_insert_8826B928(v, v->last, n - size, &val);
}
void ts4_pool_init_8826B188(Q5sNmo10PiPool *self, int n)
{
    int i;
    Q5sNmo10PiItem **p;
    self->buf = q5s_nmo10_pi_new(n);
    self->buf_end = self->buf + n;
    q5s_nmo10_pi_resize(self, n);
    p = self->first;
    self->cur = p;
    for (i = 0; i < n; i++)
        *p++ = self->buf + i;
}
static __forceinline Q5sNmo10PjItem **q5s_nmo10_pj_copy(Q5sNmo10PjItem **first, Q5sNmo10PjItem **last, Q5sNmo10PjItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sNmo10PjItem **)fn_88562DC0(dest, first, n);
        return (Q5sNmo10PjItem **)((char *)dest + n);
    }
}
static __forceinline Q5sNmo10PjItem *q5s_nmo10_pj_new(int n)
{
    u32 *raw = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * sizeof(Q5sNmo10PjItem) + 4, 4, 0, 2);
    if (raw != 0) {
        Q5sNmo10PjItem *q = (Q5sNmo10PjItem *)(raw + 1);
        Q5sNmo10PjItem *c = q;
        int i;
        *raw = n;
        for (i = n - 1; i >= 0; i--) {
            fn_886A7AC8(c);
            c++;
        }
        return q;
    }
    return 0;
}
static __forceinline void q5s_nmo10_pj_resize(Q5sNmo10PjPool *v, u32 n)
{
    Q5sNmo10PjItem *val = 0;
    u32 size = (u32)(v->last - v->first);
    if (n < size)
        v->last = q5s_nmo10_pj_copy(v->last, v->last, v->first + n);
    else
        ts4_u32vec_fill_insert_88281CA8(v, v->last, n - size, &val);
}
void ts4_pool_init_8826AE38(Q5sNmo10PjPool *self, int n)
{
    int i;
    Q5sNmo10PjItem **p;
    self->buf = q5s_nmo10_pj_new(n);
    self->buf_end = self->buf + n;
    q5s_nmo10_pj_resize(self, n);
    p = self->first;
    self->cur = p;
    for (i = 0; i < n; i++)
        *p++ = self->buf + i;
}
