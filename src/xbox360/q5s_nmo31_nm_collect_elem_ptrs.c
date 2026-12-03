/* nmo31: push a pointer to every element of the self-relative 0x1C-stride array at src+0x18 into the u32 vector at dst+0x18 (address-taken iterator, end() re-evaluated per step). LTCG route, no context. */
typedef unsigned int u32;

typedef struct Q5sNmo31Pv_Elem { u32 w[7]; } Q5sNmo31Pv_Elem;
typedef struct Q5sNmo31Pv_Arr { int off; u32 n; } Q5sNmo31Pv_Arr;
typedef struct Q5sNmo31Pv_Src { char pad[0x18]; Q5sNmo31Pv_Arr arr; } Q5sNmo31Pv_Src;
typedef struct Q5sNmo31Pv_Dst { char pad[0x18]; u32 vec[3]; } Q5sNmo31Pv_Dst;

extern void ts4_u32_vec_push_back_881898E8(void *vec, void *val);

static __inline Q5sNmo31Pv_Elem *q5s_nmo31_pv_begin(Q5sNmo31Pv_Arr *a)
{
    Q5sNmo31Pv_Elem *r = 0;
    if (a->off != -1)
        r = (Q5sNmo31Pv_Elem *)((char *)a + a->off);
    return r;
}
static __inline Q5sNmo31Pv_Elem *q5s_nmo31_pv_end(Q5sNmo31Pv_Arr *a)
{
    Q5sNmo31Pv_Elem *r = 0;
    if (a->off != -1)
        r = (Q5sNmo31Pv_Elem *)((char *)a + a->off) + a->n;
    return r;
}

u32 ts4_collect_elem_ptrs_887D06C8(Q5sNmo31Pv_Dst *d, Q5sNmo31Pv_Src *s)
{
    Q5sNmo31Pv_Elem *it;
    for (it = q5s_nmo31_pv_begin(&s->arr); it != q5s_nmo31_pv_end(&s->arr); ++it)
        ts4_u32_vec_push_back_881898E8(d->vec, &it);
    return 1;
}
