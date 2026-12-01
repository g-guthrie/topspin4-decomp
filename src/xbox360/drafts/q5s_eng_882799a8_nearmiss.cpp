/* nearmiss: 32 off (size 0x90 vs 0x88); dest induction base is dest+0x1C with an stfsx for v.z, target uses dest+0x18.
 * Insensitive to: Vec4 ctor load/store order, record layout (base/member/flat), loop form, _Construct helper,
 * perm_auto 121 candidates. Blocker: strength-reduction base choice; retry when another 0x30-record
 * uninitialized_copy/move instantiation (STL _Uninit_copy) is matched and shows the source form. */
/* uninitialized_copy for the 0x30-byte record {u32 a,b,c; Vec4 v (16-aligned at 0x10); u32 d,e,f}
 * (eng subsystem, Q5S round 3; record layout as in q5s_eng_fill_n30.cpp, 0x88279CC8). */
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

template<class T> TS4_FORCEINLINE T *Ts4UninitCopy(const T *first, const T *last, T *dest)
{
    for (; first != last; ++dest, ++first)
        new (dest) T(*first);
    return dest;
}

/* 0x882799A8: copy-construct [first, last) into dest; returns the end of dest. */
extern "C" Ts4Item30 *ts4_item30_uninit_copy_882799A8(const Ts4Item30 *first, const Ts4Item30 *last, Ts4Item30 *dest)
{
    return Ts4UninitCopy(first, last, dest);
}
