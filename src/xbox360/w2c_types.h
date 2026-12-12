/* Shared helpers for the w2c_* gameplay reconstructions (matching decompilation, Swing_DLL.xex). */
#ifndef W2C_TYPES_H
#define W2C_TYPES_H
#ifndef _MSC_VER
#define __forceinline inline
#endif
#define W2C_CAT2(a, b) a##b
#define W2C_CAT(a, b) W2C_CAT2(a, b)
#define W2C_PAD(n) char W2C_CAT(pad_, __COUNTER__)[n]
#endif
