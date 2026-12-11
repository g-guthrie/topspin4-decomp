/* Swing_DLL.xex 0x88279CC8: uninitialized_fill_n for a 0x30-byte record
 * {u32 a,b,c; Vec4 v (16-aligned at 0x10); u32 d,e,f}.
 * Codegen: the {a,b,c} base class gives the p-relative stores for the first
 * three words; the force-inlined template helper gives the `mr r10,r4`
 * subic. counter; the Vec4 copy loads x, w, z, y in that order. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define TS4_ALIGN16 __declspec(align(16))
#define TS4_FORCEINLINE __forceinline
#else
#define TS4_ALIGN16 __attribute__((aligned(16)))
#define TS4_FORCEINLINE inline
#endif

struct TS4_ALIGN16 Ts4Vec4c {
    float x, y, z, w;
    Ts4Vec4c(const Ts4Vec4c &o)
    {
        float a = o.x, d = o.w, c = o.z, b = o.y;
        x = a; y = b; z = c; w = d;
    }
};
struct Ts4Item30Head { u32 a, b, c; };
struct Ts4Item30 : Ts4Item30Head { Ts4Vec4c v; u32 d, e, f; };

#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif

template<class T> TS4_FORCEINLINE T *Ts4UninitFillN(T *p, u32 n, const T &val)
{
    if (0 < n) do { new (p) T(val); ++p; } while (--n);
    return p;
}

extern "C" Ts4Item30 *ts4_item30_uninit_fill_n_88279CC8(Ts4Item30 *p, u32 n, const Ts4Item30 *val)
{
    return Ts4UninitFillN(p, n, *val);
}
