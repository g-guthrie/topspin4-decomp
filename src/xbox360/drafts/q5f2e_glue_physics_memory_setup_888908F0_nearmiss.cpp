/* nearmiss: 119 off by shift, really 1 missing instruction + register renumbering (no perm run); 0x888908F0. Blocker: target has a dead `clrlwi r11,r5,24` (zero-extended u8 third argument) just before the first call; without it the candidate is 4 bytes short and sys/lbl bases take r29/r25/r28 instead of r28/r23/r29. Tried: unused u8 param, dead local int store, passing it to ts4_create_object_88189F18 (extern mismatch gives `mr r3,r5`, 28 off; noinline COMDAT copy or separate-TU copy with an unused param drops the argument). LTCG /Oc, context flags(/Ob1): d1_band1_fac_88189330.c, d3b_000.c, d8rc_counted_ref_releasers_8841B360.cpp, noop_functions.c, pp1_pool_primer.c. */
/* 0x888908F0: physics memory setup: one shared system object, then two 0x330-byte memory blocks, each registered,
 * given a fresh 8-byte counted marker as the global and a zeroed work buffer of `size` bytes. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern "C" void *memset(void *, int, unsigned int);
#pragma function(memset)
#define FI static __forceinline
#else
#include <string.h>
#define FI static inline
#endif
struct Sys { virtual void destroy(int flags); char pad4[0xc]; int refs; };
struct Mem { virtual void v0(); virtual void v1(); virtual void set_buffer(void *buf, u32 size); };
struct Tls { virtual void *alloc(u32 align, u32 size, int kind); };
struct Marker { void *vt; unsigned short size; unsigned short refs; };
struct Self { char pad0[0x1c]; u32 arg; Mem *mem[2]; };
extern "C" {
extern u32 lbl_88CACF08;
extern char lbl_880DCEE8[];
extern void *(*lbl_88B3C1FC)(u32 size, u32 align);
void *KeTlsGetValue(u32 index);
void *fn_8841A510(void *pool, int size, int tag);
Sys *ts4_create_object_88189F18(void);
Mem *fn_88419F50(void *p, Sys *sys, int a);
void ts4_noop_888905B8(void);
void ts4_if_get_u8_lbl_88CAD334_8841B958(Sys *sys, Mem *mem, void (*fn)(void), u32 arg);
void ts4_set_global_counted_88189D98(Marker *m);
}
FI void *pool_alloc(int tag, int size) { void *p = KeTlsGetValue(lbl_88CACF08); return fn_8841A510(p, size, tag); }
FI Mem *setup(Self *o, Sys *sys, Mem **slot, u32 size)
{
    void *p = lbl_88B3C1FC(0x330, 0x10);
    Mem *m = p ? fn_88419F50(p, sys, 0) : 0;
    Marker *k;
    void *buf;
    *slot = m;
    ts4_if_get_u8_lbl_88CAD334_8841B958(sys, m, ts4_noop_888905B8, o->arg);
    k = (Marker *)pool_alloc(0x15, 8);
    k->vt = lbl_880DCEE8;
    k->size = 8;
    k->refs = 1;
    ts4_set_global_counted_88189D98(k);
    buf = ((Tls *)KeTlsGetValue(lbl_88CACF08))->alloc(0x10, size, 1);
    memset(buf, 0, size);
    m->set_buffer(buf, size);
    return m;
}
extern "C" void ts4_physics_memory_setup_888908F0(Self *o, u32 size, u8 flag)
{
    Sys *sys = ts4_create_object_88189F18();
    setup(o, sys, &o->mem[0], size);
    setup(o, sys, &o->mem[1], size);
    if (--sys->refs == 0)
        sys->destroy(1);
}
