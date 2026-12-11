/* std::vector<52-byte record>::_M_fill_insert (STLport shape, eng subsystem, Q5S r3e7): insert n copies of *x before pos,
 * in place when capacity allows (placement memcpy copies, copy_backward through the out-of-line operator= 0x881AC4B0,
 * fill through 0x881AC438), else through the reallocating insert 0x881ABCC0.
 * ucopy needs the source pointer copied to a local before the destination (else the 0x34 constant and elems_after swap
 * callee-saved registers), and the first call reads self->last again (else the dest copy lands after the compare).
 * 0x881AC4B0 must stay out of the LTCG context: with its body the compiler keeps the dest in r3 across the call. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct EngRec34 { unsigned char w[0x34]; } EngRec34;
typedef struct EngRec34Vec { EngRec34 *first; EngRec34 *last; EngRec34 *end; } EngRec34Vec;

extern void ts4_vector_realloc_insert_881ABCC0(EngRec34Vec *v, EngRec34 *where, const EngRec34 *val, unsigned n);
extern void ts4_copy_block34_881AC4B0(EngRec34 *dst, EngRec34 *src);
extern void ts4_item34_fill_881AC438(EngRec34 *first, EngRec34 *last, const EngRec34 *val);

static __forceinline EngRec34 *rec34_ucopy(EngRec34 *first, EngRec34 *last, EngRec34 *dest)
{
    EngRec34 *s = first;
    EngRec34 *d = dest;
    for (; s != last; ++d, ++s)
        if (d) *d = *s;
    return d;
}
static __forceinline void rec34_ufill_n(EngRec34 *dest, u32 n, const EngRec34 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void rec34_copy_backward(EngRec34 *first, EngRec34 *last, EngRec34 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        ts4_copy_block34_881AC4B0(--result, --last);
}

void ts4_rec34vec_fill_insert_881AB978(EngRec34Vec *self, EngRec34 *pos, u32 n, const EngRec34 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            EngRec34 x_copy = *x;
            const u32 elems_after = self->last - pos;
            EngRec34 *old_finish = self->last;
            if (elems_after > n) {
                rec34_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                rec34_copy_backward(pos, old_finish - n, old_finish);
                ts4_item34_fill_881AC438(pos, pos + n, &x_copy);
            } else {
                rec34_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                rec34_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                ts4_item34_fill_881AC438(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_881ABCC0(self, pos, x, n);
        }
    }
}
