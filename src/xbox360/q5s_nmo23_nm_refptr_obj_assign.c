/*
 * Derived-object operator=: assign the base part (ts4_call_seq_fn_8819B0C8_881CE548), then the
 * intrusive counted reference at +0x38 (release old via ts4_if_atomic_interlocked_dec_881876D0,
 * add-ref new with an interlocked increment), then the string at +0x3c.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_refptr_obj_assign.c
 *          ts4_refptr_obj_assign_881D5A38=0x881D5A38 --flags /Oc   -> MATCH size 0x9c (ltcg)
 * Shape: the counted-pointer assignment is an inline helper taking slot pointers with a nested
 * inline release(); this gives the `clrrwi r3,r11,0` copy of the compared pointer (writing it
 * inline in the caller, or through a slot accessor, loads into r3 directly: 31 off).
 */
typedef unsigned int u32;
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
#ifdef _MSC_VER
#define Q5S_NMO23_RA_INLINE static __inline
#else
#define Q5S_NMO23_RA_INLINE static inline
#endif
typedef struct Q5sNmo23RaCounted { void *vt; volatile long refs; } Q5sNmo23RaCounted;
typedef struct Q5sNmo23RaObj { char base[0x38]; Q5sNmo23RaCounted *ref; char *name; } Q5sNmo23RaObj;
extern long ts4_if_atomic_interlocked_dec_881876D0(Q5sNmo23RaCounted *c);
extern void ts4_call_seq_fn_8819B0C8_881CE548(void *dst, const void *src);
extern void ts4_if_call_seq_u32_off0_8819B0C8(char **dst, char *const *src);

Q5S_NMO23_RA_INLINE void q5s_nmo23_ra_release(Q5sNmo23RaCounted **pp)
{
    if (*pp != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(*pp);
        *pp = 0;
    }
}
Q5S_NMO23_RA_INLINE void q5s_nmo23_ra_assign(Q5sNmo23RaCounted **pp, Q5sNmo23RaCounted *const *op)
{
    if (*pp != *op) {
        q5s_nmo23_ra_release(pp);
        *pp = *op;
        if (*pp != 0)
            _InterlockedIncrement(&(*pp)->refs);
    }
}
/* 0x881D5A38 */
void ts4_refptr_obj_assign_881D5A38(Q5sNmo23RaObj *self, const Q5sNmo23RaObj *src)
{
    ts4_call_seq_fn_8819B0C8_881CE548(self, src);
    q5s_nmo23_ra_assign(&self->ref, &src->ref);
    ts4_if_call_seq_u32_off0_8819B0C8(&self->name, &src->name);
}
