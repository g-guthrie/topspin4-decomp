/* nearmiss: 11 off (saved-register swap name r29/flags r28 vs target r28/r29, and the count load in r9 vs r11); concrete blocker: regalloc tool limit, perm_auto --targeted 656 candidates found no improvement over baseline 11; RAII-lock, member form, flags-copy, int flags, open-coded strcpy and statement swaps all tested (11-30 off). The global symbol is lbl_88D3E3C0 (items) with the count at items[-2]. */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
typedef unsigned int cx_uptr;
#else
typedef unsigned long cx_uptr;
#endif
extern "C" {
char *strcpy(char *, const char *);
cx_uptr RtlEnterCriticalSection(cx_uptr);
cx_uptr RtlLeaveCriticalSection(cx_uptr);
struct cx_holder { void *vt; unsigned int f4; unsigned char cs[0x1c]; };
struct cx_holder *ts4_global_holder_88198C50(void);
}
#ifdef _MSC_VER
#pragma intrinsic(strcpy)
#endif
struct RegObj;
struct RegTable { int count; int pad; RegObj *items[1]; };
extern "C" RegTable lbl_88D3E3B8;
extern "C" RegObj *lbl_88D3E3C0[];
#define REG_ITEMS (lbl_88D3E3C0)
#define REG_COUNT (((int *)REG_ITEMS)[-2])
struct RegObj {
    virtual void s0(); virtual void s1(); virtual void s2();
    virtual void Open(int a, int b, unsigned int flags, int c);
    int f04;
    char name[0x64];      /* +0x08 */
    int index;            /* +0x6c */
    int f70;
    int f74;
    int Register(const char *name, int a, unsigned int flags);
};
extern "C" int ts4_registry_add_88198D48(RegObj *self, const char *name, int a, unsigned int flags)
{
    RtlEnterCriticalSection((cx_uptr)ts4_global_holder_88198C50()->cs);
    self->index = REG_COUNT;
    if (flags & 0x10) { flags &= ~0x10u; self->f74 = -1; }
    strcpy(self->name, name);
    self->Open(a, 0, flags, 0);
    { int n = REG_COUNT++; REG_ITEMS[n] = self; }
    RtlLeaveCriticalSection((cx_uptr)ts4_global_holder_88198C50()->cs);
    return 1;
}
