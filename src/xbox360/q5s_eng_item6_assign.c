/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8).
 * vector<{u16[3]}>::operator= (STLport, trivially copyable 6-byte elements), same shape as
 * q5s_eng_u32vec_assign.c; allocator 0x881A9828 as in me_ts4_vector_realloc_insert_u16x3_881A9298.c.
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_item6_assign.json.
 */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Ts4Item6 { u16 v[3]; } Ts4Item6;
typedef struct Ts4Item6Vec { Ts4Item6 *first; Ts4Item6 *last; Ts4Item6 *end; } Ts4Item6Vec;

extern Ts4Item6 *ts4_if_call_seq_u32_lbl_88D45B38_881A9828(Ts4Item6 **alloc, unsigned int n);
extern void ts4_destroy_owned_object(void *p);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

static __inline void ts4_copy_trivial(const Ts4Item6 *first, const Ts4Item6 *last, Ts4Item6 *dest)
{
    if (last != first)
        fn_88562DC0(dest, first, (u32)((const char *)last - (const char *)first));
}

static __inline Ts4Item6 *ts4_item6vec_allocate_and_copy(Ts4Item6Vec *self, u32 n, const Ts4Item6 *first, const Ts4Item6 *last)
{
    Ts4Item6 *result = n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_881A9828(&self->end, n) : 0;
    ts4_copy_trivial(first, last, result);
    return result;
}

/* 0x881A7FF8 */
Ts4Item6Vec *ts4_item6vec_assign_881A7FF8(Ts4Item6Vec *self, const Ts4Item6Vec *x)
{
    if (x != self) {
        const u32 xlen = x->last - x->first;
        if (xlen > (u32)(self->end - self->first)) {
            Ts4Item6 *tmp = ts4_item6vec_allocate_and_copy(self, xlen, x->first, x->last);
            ts4_destroy_owned_object(self->first);
            self->first = tmp;
            self->end = tmp + xlen;
        } else if ((u32)(self->last - self->first) >= xlen) {
            ts4_copy_trivial(x->first, x->last, self->first);
        } else {
            ts4_copy_trivial(x->first, x->first + (self->last - self->first), self->first);
            ts4_copy_trivial(x->first + (self->last - self->first), x->last, self->last);
        }
        self->last = self->first + xlen;
    }
    return self;
}
