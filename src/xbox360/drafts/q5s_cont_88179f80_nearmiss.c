/* nearmiss: 4 off; the second (0x1C-item) vector copy emits mulli r11,r29,0x1c after stw r3,0(r28) and loads src->first before src->last, swapped vs target; perm_auto (134 candidates, -j 1) found no improvement. Check: python3 tools/fn_check_ltcg.py <this> ts4_rec24_copy_construct_88179F80=0x88179F80 --flags /Oc --include ts4_if_call_seq_u32_lbl_88D45B38_88178B78 --include ts4_if_call_seq_u32_lbl_88D45B38_88278A68 --context flags(/Ob1):src/xbox360/fk_000.c --context flags(/Ob1):src/xbox360/fk2_001.c --context src/xbox360/pp1_pool_primer.c */
/* Copy constructor of a 0x24-byte record {word; word; float; vector<0x60-byte item>; vector<0x1C-byte item>} (cont, r8). */
#ifndef _MSC_VER
#define __forceinline inline
typedef long long __int64;
#define __declspec(x)
#endif
typedef __declspec(align(16)) struct ContItem60 { unsigned __int64 q[12]; } ContItem60;
typedef struct ContItem60Vec { ContItem60 *first; ContItem60 *last; ContItem60 *end; } ContItem60Vec;
typedef struct ContItem1C { unsigned int w[7]; } ContItem1C;
typedef struct ContItem1CVec { ContItem1C *first; ContItem1C *last; ContItem1C *end; } ContItem1CVec;
typedef struct ContRec24 { unsigned int a; unsigned int b; float c; ContItem60Vec items; ContItem1CVec spans; } ContRec24;

ContItem60 *ts4_if_call_seq_u32_lbl_88D45B38_88178B78(ContItem60 **owner, unsigned int n);
ContItem1C *ts4_if_call_seq_u32_lbl_88D45B38_88278A68(ContItem1C **owner, unsigned int n);

static __forceinline ContItem60 *item60_ucopy(const ContItem60 *first, const ContItem60 *last, ContItem60 *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) *dest = *first;
    return dest;
}

static __forceinline void item60_vec_copy(ContItem60Vec *v, const ContItem60Vec *src)
{
    unsigned int n = src->last - src->first;
    ContItem60 **end_slot = &v->end;
    ContItem60 *p;
    v->first = 0;
    v->last = 0;
    *end_slot = 0;
    p = n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_88178B78(&v->end, n) : 0;
    v->first = p;
    v->last = p;
    v->end = p + n;
    v->last = item60_ucopy(src->first, src->last, v->first);
}

static __forceinline ContItem1C *item1c_ucopy(const ContItem1C *first, const ContItem1C *last, ContItem1C *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) *dest = *first;
    return dest;
}

static __forceinline void item1c_vec_copy(ContItem1CVec *v, const ContItem1CVec *src)
{
    unsigned int n = src->last - src->first;
    ContItem1C **end_slot = &v->end;
    ContItem1C *p;
    v->first = 0;
    v->last = 0;
    *end_slot = 0;
    p = n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_88278A68(&v->end, n) : 0;
    v->first = p;
    v->last = p;
    v->end = p + n;
    v->last = item1c_ucopy(src->first, src->last, p);
}

/* 0x88179F80 */
ContRec24 *ts4_rec24_copy_construct_88179F80(ContRec24 *t, const ContRec24 *src)
{
    t->a = src->a;
    t->b = src->b;
    t->c = src->c;
    item60_vec_copy(&t->items, &src->items);
    item1c_vec_copy(&t->spans, &src->spans);
    return t;
}
