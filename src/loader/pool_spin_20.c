/* STLport _STLP_mutex_spin<0>::_M_do_lock on the pool lock (cont, r8). */
extern long _InterlockedExchange(volatile long *value, long v);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedExchange)
#endif

extern volatile long lbl_83544FA8;      /* pool spin lock word */
extern unsigned lbl_83544FB8;           /* _STLP_mutex_spin<0>::__last */
extern unsigned lbl_8352F690;           /* _STLP_mutex_spin<0>::__max */
unsigned long ts4_tailcall_fn_83415B08_8340CE90(unsigned long ms);   /* Sleep */

static __inline void ts4_nsec_sleep(int log_nsec)
{
    if (log_nsec <= 20)
        ts4_tailcall_fn_83415B08_8340CE90(1);
    else
        ts4_tailcall_fn_83415B08_8340CE90(1u << (log_nsec - 20));
}

/* 0x830A50C0 */
void fn_830A50C0(void)
{
    volatile long *lock = &lbl_83544FA8;
    if (_InterlockedExchange(lock, 1)) {
        unsigned my_spin_max = lbl_8352F690;
        unsigned my_last_spins = lbl_83544FB8;
        volatile unsigned junk = 17;
        unsigned i;
        for (i = 0; i < my_spin_max; ++i) {
            if (i < my_last_spins / 2 || *lock) {
                junk *= junk; junk *= junk;
                junk *= junk; junk *= junk;
                continue;
            } else {
                if (!_InterlockedExchange(lock, 1)) {
                    lbl_83544FB8 = i;
                    lbl_8352F690 = 1000;
                    return;
                }
            }
        }
        lbl_8352F690 = 30;
        for (i = 0;; ++i) {
            int log_nsec = i + 6;
            if (log_nsec > 27) log_nsec = 27;
            if (!_InterlockedExchange(lock, 1))
                break;
            ts4_nsec_sleep(log_nsec);
        }
    }
}
