/* Swing_DLL.xex 0x8861CE00: opens field `hash` of handle `in` as a byte range of
 * strlen(s)+1 into `out` (ts4_init_range_and_run_service_opt_88165D80, which
 * takes the hash by address, so it is copied into a local), then writes the
 * string through slot 11 (+0x2C) of the range object; returns out. */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Out { u32 f0, f4, f8; } Out;
typedef struct In { void *svc; u32 tag; } In;
typedef struct Ts4Obj { void **vt; } Ts4Obj;
typedef void (*Ts4SlotStr)(Ts4Obj *self, Out *arg, u32 a, const char *s, u32 n);
#ifdef _MSC_VER
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
extern void *ts4_init_range_and_run_service_opt_88165D80(Out *out, In *in, u32 a, u32 count);

Out *ts4_handle_set_str_field_8861CE00(Out *out, In *in, u32 hash, const char *s)
{
    u32 len = (u32)strlen(s);
    u32 h = hash;
    u32 n = len + 1;
    ts4_init_range_and_run_service_opt_88165D80(out, in, (u32)(unsigned long)&h, n);
    ((Ts4SlotStr)((Ts4Obj *)(unsigned long)out->f0)->vt[11])((Ts4Obj *)(unsigned long)out->f0, out, out->f4, s, n);
    return out;
}
