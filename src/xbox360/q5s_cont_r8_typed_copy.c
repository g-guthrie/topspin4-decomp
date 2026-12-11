/* q5s_cont r8: typed self-relative value copy (LTCG route, /Oc). */
#include "include/ts4/ts4.h"

typedef struct Ts4TypeHash { unsigned int v; } Ts4TypeHash;
typedef struct Ts4TypedRef { int off; Ts4TypeHash type; } Ts4TypedRef;
typedef struct Ts4TypedF32 { unsigned int head; float value; } Ts4TypedF32;
typedef struct Ts4TypedU8 { unsigned int head; unsigned char value; } Ts4TypedU8;
typedef struct Ts4TypedU32 { unsigned int head; unsigned int value; } Ts4TypedU32;

#define TS4_TYPED_COPY(NAME, T) \
static __inline void NAME(Ts4TypedRef *d, const Ts4TypedRef *s, unsigned int type) \
{ \
    if (d->off != -1 && s->off != -1 && d->type.v == type) { \
        T *dv = (T *)((char *)d + d->off); \
        const T *sv = (const T *)((const char *)s + s->off); \
        dv->head = sv->head; \
        dv->value = sv->value; \
    } \
}
TS4_TYPED_COPY(ts4_typed_copy_f32, Ts4TypedF32)
TS4_TYPED_COPY(ts4_typed_copy_u8, Ts4TypedU8)
TS4_TYPED_COPY(ts4_typed_copy_u32, Ts4TypedU32)

/* 0x8817B7B0: when both refs carry the same type hash, copy the referenced value
 * (header word plus a float, byte or word payload, chosen by the hash). */
void ts4_typed_ref_copy_8817B7B0(Ts4TypedRef *d, const Ts4TypedRef *s)
{
    {
        Ts4TypeHash k = s->type;
        if (d->type.v != k.v)
            return;
    }
    switch (d->type.v) {
    case 0x66A6EBEFu: ts4_typed_copy_f32(d, s, 0x66A6EBEFu); break;
    case 0xBB112A18u: ts4_typed_copy_f32(d, s, 0xBB112A18u); break;
    case 0x4F96D5ADu: ts4_typed_copy_u8(d, s, 0x4F96D5ADu); break;
    case 0xAB25C3ADu: ts4_typed_copy_u32(d, s, 0xAB25C3ADu); break;
    case 0x63D9A4EAu: ts4_typed_copy_u32(d, s, 0x63D9A4EAu); break;
    case 0xE306A671u: ts4_typed_copy_u32(d, s, 0xE306A671u); break;
    }
}
