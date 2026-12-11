/* 0x882835C8: std::vector vector insert of 16-byte items copied through ts4_if_call_seq_u32_off0_88282F38, range-destroyed by ts4_loop_call_seq_u32_off4_88282DF0. Same _Insert_n grow path as 0x8817A2A0. */
/* Matched on /Oc (work/army/ME/v.py chk); the newcap sum uses an inline ternary to reproduce the operand order. */
typedef struct Item { unsigned w[4]; } Item;
typedef struct Vec { Item *begin; Item *end; Item *cap; } Vec;
extern void *lbl_88D45B38;
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned size, unsigned align, void *owner);
void ts4_if_call_seq_u32_off0_88282F38(Item *dest, const Item *src);
void ts4_loop_call_seq_u32_off4_88282DF0(Item *first, Item *last);
void ts4_destroy_owned_object(void *p);
static __inline Item *ucopy(Item *first, Item *last, Item *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) ts4_if_call_seq_u32_off0_88282F38(dest, first);
    return dest;
}
static __inline Item *ufill(Item *dest, unsigned n, const Item *val)
{
    for (; n; --n, ++dest)
        if (dest) ts4_if_call_seq_u32_off0_88282F38(dest, val);
    return dest;
}
void ts4_vector_realloc_insert_882835C8(Vec *v, Item *where, const Item *val, unsigned n)
{
    unsigned size = v->end - v->begin;
    unsigned newcap = size + *(size < n ? &n : &size);
    Item *nb = 0;
    Item *d;
    if (newcap)
        nb = (Item *)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, newcap * 16, 4, &v->cap);
    d = ucopy(v->begin, where, nb);
    if (n == 1) {
        if (d) ts4_if_call_seq_u32_off0_88282F38(d, val);
        d++;
    } else {
        d = ufill(d, n, val);
    }
    d = ucopy(where, v->end, d);
    ts4_loop_call_seq_u32_off4_88282DF0(v->begin, v->end);
    ts4_destroy_owned_object(v->begin);
    v->begin = nb;
    v->end = d;
    v->cap = nb + newcap;
}
