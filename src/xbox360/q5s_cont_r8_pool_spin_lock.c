/* STLport _STLP_mutex_spin<0>::_M_do_lock on the pool lock (cont, r8). */
extern long _InterlockedExchange(volatile long *value, long v);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedExchange)
#endif

extern volatile long lbl_88D49350;      /* pool spin lock word */
extern unsigned lbl_88D49360;           /* _STLP_mutex_spin<0>::__last */
extern unsigned lbl_88C45880;           /* _STLP_mutex_spin<0>::__max */
void ts4_tailcall_fn_88584548_8857AFE8(unsigned ms);   /* Sleep */

static __inline void ts4_nsec_sleep(int log_nsec)
{
    if (log_nsec <= 20)
        ts4_tailcall_fn_88584548_8857AFE8(1);
    else
        ts4_tailcall_fn_88584548_8857AFE8(1u << (log_nsec - 20));
}

/* 0x8815E358 */
void ts4_pool_spin_lock_8815E358(void)
{
    volatile long *lock = &lbl_88D49350;
    if (_InterlockedExchange(lock, 1)) {
        unsigned my_spin_max = lbl_88C45880;
        unsigned my_last_spins = lbl_88D49360;
        volatile unsigned junk = 17;
        unsigned i;
        for (i = 0; i < my_spin_max; ++i) {
            if (i < my_last_spins / 2 || *lock) {
                junk *= junk; junk *= junk;
                junk *= junk; junk *= junk;
                continue;
            } else {
                if (!_InterlockedExchange(lock, 1)) {
                    lbl_88D49360 = i;
                    lbl_88C45880 = 1000;
                    return;
                }
            }
        }
        lbl_88C45880 = 30;
        for (i = 0;; ++i) {
            int log_nsec = i + 6;
            if (log_nsec > 27) log_nsec = 27;
            if (!_InterlockedExchange(lock, 1))
                break;
            ts4_nsec_sleep(log_nsec);
        }
    }
}
