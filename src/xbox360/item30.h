#ifndef TS4_ITEM30_H
#define TS4_ITEM30_H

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

#endif
