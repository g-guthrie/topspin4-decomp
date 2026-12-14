extern long _InterlockedDecrement(volatile long *value);
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, _InterlockedIncrement)
#endif

typedef struct Device {
    char pad[0xc];
    volatile long refs;                 /* +0x0C */
    char pad10[0x54 - 0x10];
    char cs[0x1c];                      /* +0x54 critical section */
} Device;

extern int ts4l_import_RtlInitializeCriticalSection_83517608(void *cs);
extern long fn_8316EC78(Device *d, int a);

/* 0x8316F010: first reference initialises the lock and runs setup; undo the ref on failure. */
long fn_8316F010(Device *d)
{
    long hr = 0;
    if ((unsigned long)_InterlockedIncrement(&d->refs) == 1) {
        ts4l_import_RtlInitializeCriticalSection_83517608(d->cs);
        hr = fn_8316EC78(d, 0);
        if (hr < 0)
            _InterlockedDecrement(&d->refs);
    }
    return hr;
}
