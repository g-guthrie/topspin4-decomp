/* Remove entry idx from the two parallel arrays of a list object (0x881D92F8).
   The first array holds 4-byte objects destroyed through fn_881F26C0
   (destroy-range, count 1); both arrays close the gap with memmove
   (fn_88562DC0). Then the object's slot 0x20 hook is told about the removal.
   Verified byte-exact (nmo28) with:
     TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
       src/xbox360/q5s_nmo28_nm_list_remove_at.c
       ts4_list_remove_at_881D92F8=0x881D92F8 --flags /Oc */
typedef unsigned int q5s_nmo28_ev_u32;
typedef struct Q5sNmo28EvVec { void *alloc; q5s_nmo28_ev_u32 *data; q5s_nmo28_ev_u32 count; } Q5sNmo28EvVec;
typedef struct Q5sNmo28Ev Q5sNmo28Ev;
typedef struct Q5sNmo28EvVt { void *s0[8]; void (*removed)(Q5sNmo28Ev *s, q5s_nmo28_ev_u32 idx); } Q5sNmo28EvVt;
struct Q5sNmo28Ev {
    Q5sNmo28EvVt *vt;
    unsigned char pad[8];
    Q5sNmo28EvVec a;  /* +0x0c */
    unsigned char pad2[4];
    Q5sNmo28EvVec b;  /* +0x1c */
};
extern void fn_881F26C0(q5s_nmo28_ev_u32 *first, q5s_nmo28_ev_u32 n);
extern void *fn_88562DC0(void *dst, const void *src, q5s_nmo28_ev_u32 n);

int ts4_list_remove_at_881D92F8(Q5sNmo28Ev *self, q5s_nmo28_ev_u32 idx)
{
    Q5sNmo28EvVec *a = &self->a;
    Q5sNmo28EvVec *b;
    q5s_nmo28_ev_u32 n = a->count - idx - 1;
    fn_881F26C0(&a->data[idx], 1);
    if (n != 0)
        fn_88562DC0(&a->data[idx], &a->data[idx] + 1, n * 4);
    a->count--;
    b = &self->b;
    n = b->count - idx - 1;
    if (n != 0)
        fn_88562DC0(&b->data[idx], &b->data[idx] + 1, n * 4);
    b->count--;
    self->vt->removed(self, idx);
    return 1;
}
