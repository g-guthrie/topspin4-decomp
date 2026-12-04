/* Runner system singleton: with the thread-slot word swapped to lbl_88D3E3A4, allocate the 8-byte system
 * object (ts4_dispatch2_88199068, request {1000, 0}); its inline ctor stores vtable lbl_880DD464, clears
 * the manager slot, and (slot swapped again) allocates and constructs the 0xD4-byte pool manager
 * (ts4_pool_mgr_ctor_88195260), resets the slot through ts4_if_call_seq_u32_off0_88197260 and stores it.
 * The system pointer (or 0) goes to lbl_88D3E3A8, then fn_881954A8 runs and the slot word is restored.
 * Callers use the fn_ name (q5s_nmo18_nm_tp_runner_fwd.c), so it keeps it.
 * Matching: the system ctor must be __forceinline (plain __inline is not inlined); the manager-slot
 * clear goes through a pointer to the field (lever N) so the global load comes before the vtable store.
 * LTCG route, /Oc, no context. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern void *lbl_88D3E3A4;
extern void *lbl_88D3E3A8;
extern char lbl_880DD464[];
extern void *ts4_thread_slot_word_exchange_88198CE0(void *);
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
extern void *ts4_pool_mgr_ctor_88195260(void *mem);
extern void ts4_if_call_seq_u32_off0_88197260(void **slot);
extern void fn_881954A8(void);
typedef struct Q5sNmo21SySys { void *vt; void *mgr; } Q5sNmo21SySys;
static __inline void *q5s_nmo21_sy_new(u32 size)
{
    u32 req[2];
    req[0] = 1000;
    req[1] = 0;
    return ts4_dispatch2_88199068(0, size, req);
}
static __forceinline void q5s_nmo21_sy_ctor(Q5sNmo21SySys *s)
{
    void *old;
    void *m;
    void *mgr;
    s->vt = lbl_880DD464;
    { void **q = &s->mgr; *q = 0; }
    old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    m = q5s_nmo21_sy_new(0xD4);
    mgr = m ? ts4_pool_mgr_ctor_88195260(m) : 0;
    ts4_if_call_seq_u32_off0_88197260(&s->mgr);
    s->mgr = mgr;
    ts4_thread_slot_word_exchange_88198CE0(old);
}
void fn_88195368(void)
{
    void *old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    Q5sNmo21SySys *s = (Q5sNmo21SySys *)q5s_nmo21_sy_new(8);
    if (s) {
        q5s_nmo21_sy_ctor(s);
        lbl_88D3E3A8 = s;
    } else {
        lbl_88D3E3A8 = 0;
    }
    fn_881954A8();
    ts4_thread_slot_word_exchange_88198CE0(old);
}
