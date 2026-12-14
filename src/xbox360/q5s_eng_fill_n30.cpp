/* Swing_DLL.xex 0x88279CC8: uninitialized_fill_n for a 0x30-byte record
 * {u32 a,b,c; Vec4 v (16-aligned at 0x10); u32 d,e,f}.
 * Codegen: the {a,b,c} base class gives the p-relative stores for the first
 * three words; the force-inlined template helper gives the `mr r10,r4`
 * subic. counter; the Vec4 copy loads x, w, z, y in that order. */
#include "item30.h"

template<class T> TS4_FORCEINLINE T *Ts4UninitFillN(T *p, u32 n, const T &val)
{
    if (0 < n) do { new (p) T(val); ++p; } while (--n);
    return p;
}

extern "C" Ts4Item30 *ts4_item30_uninit_fill_n_88279CC8(Ts4Item30 *p, u32 n, const Ts4Item30 *val)
{
    return Ts4UninitFillN(p, n, *val);
}
