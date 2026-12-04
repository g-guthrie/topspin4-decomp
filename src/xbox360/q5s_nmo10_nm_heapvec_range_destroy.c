/* Swing_DLL.xex 0x88233678-0x88233704: destroy a range [first, last) of 0x14-byte records
 * that start with an engine-heap u32 vector: per record, inline clear() (erase(begin,end)
 * via the fn_88562DC0 copy helper), then the inline heap free (main heap lbl_88D45B38 when
 * present, else CRT free fn_885651F8, declared noalias as in q5s_rend_dtor_vec_pair.c).
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c; a separate loop pointer `p`
 * (not the parameter) gives the target's mr order. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#define NOALIAS __declspec(noalias)
#else
#define INL static inline
#define NOALIAS
#endif
typedef struct Q5sNmo10HrEl { u32 *first; u32 *last; int size; u32 x; u32 y; } Q5sNmo10HrEl;
extern void *lbl_88D45B38;
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);
extern NOALIAS void fn_885651F8(void *data);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
INL u32 *q5s_nmo10_hr_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_hr_free(Q5sNmo10HrEl *b)
{
    if (b->first) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->first, b->size);
        else
            fn_885651F8(b->first);
    }
}
void ts4_heapvec_range_destroy_88233678(Q5sNmo10HrEl *first, Q5sNmo10HrEl *last)
{
    Q5sNmo10HrEl *p;
    for (p = first; p != last; p++) {
        p->last = q5s_nmo10_hr_copy(p->last, p->last, p->first);
        q5s_nmo10_hr_free(p);
    }
}
