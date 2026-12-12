#ifndef W2B_TYPES_H
#define W2B_TYPES_H
/* W2B: shared helpers for the w2b_* gameplay sources (Top Spin 4, Xbox 360, Swing_DLL.xex). */
typedef unsigned char w2b_u8;
typedef unsigned int w2b_u32;
#define W2B_PAD2(a, b) char pad_##a[(b) - (a)]
#endif
