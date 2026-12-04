/* vector<u32>::operator= (STLport, trivially copyable 4-byte elements) (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

typedef struct Ts4U32Vec { u32 *first; u32 *last; u32 *end; } Ts4U32Vec;

extern u32 *ts4_if_call_seq_u32_lbl_88D45B38_88162340(u32 **alloc, unsigned int n);
extern void ts4_destroy_owned_object(void *p);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

static __inline void ts4_copy_trivial(const u32 *first, const u32 *last, u32 *dest)
{
    if (last != first)
        fn_88562DC0(dest, first, (u32)((const char *)last - (const char *)first));
}

static __inline u32 *ts4_u32vec_allocate_and_copy(Ts4U32Vec *self, u32 n, const u32 *first, const u32 *last)
{
    u32 *result = n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&self->end, n) : 0;
    ts4_copy_trivial(first, last, result);
    return result;
}

/* 0x881BD170 */
Ts4U32Vec *ts4_u32vec_assign_881BD170(Ts4U32Vec *self, const Ts4U32Vec *x)
{
    if (x != self) {
        const u32 xlen = x->last - x->first;
        if (xlen > (u32)(self->end - self->first)) {
            u32 *tmp = ts4_u32vec_allocate_and_copy(self, xlen, x->first, x->last);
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
