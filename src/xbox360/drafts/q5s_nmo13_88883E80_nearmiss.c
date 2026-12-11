/* nearmiss: 1 off; blocker: the r13 read. nmo13 2026-12-02.
 * Swing_DLL.xex 0x88883E80: is p inside the current stack? r13 is the processor control block: when its word at
 * +0x6c is zero the bounds are (+0x74 low, +0x70 high), otherwise the alternate (+0x7c low, +0x78 high); returns
 * low <= p && high >= p as a u8, with signed compares.
 * The target reads r13 with `mr r11,r13`. __gregister_get(13) cast to a pointer gives `clrrwi r11,r13,0` (1 off) with
 * every cast tried: (u32), (int), (long), (unsigned long), through a u64 local, and no cast. Declaring it as returning
 * void * gives 3 off. __getReg/__readr13 are not intrinsics here. The rest of the body is exact.
 * Also used as LTCG context (flags(/Ob0)) by callers that keep values in r4-r9 across the call (0x88613570). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
unsigned __int64 __gregister_get(int);
#pragma intrinsic(__gregister_get)
typedef unsigned int Q5sNmo13Up;
#else
typedef unsigned long Q5sNmo13Up;
static unsigned long long __gregister_get(int r) { (void)r; return 0; }
#endif
typedef struct Q5sNmo13Pcr { char pad[0x6c]; int alt; int hi0; int lo0; int hi1; int lo1; } Q5sNmo13Pcr;

u8 fn_88883E80(int p)
{
    Q5sNmo13Pcr *c = (Q5sNmo13Pcr *)(Q5sNmo13Up)__gregister_get(13);
    int lo, hi;
    if (c->alt == 0) {
        lo = c->lo0;
        hi = c->hi0;
    } else {
        lo = c->lo1;
        hi = c->hi1;
    }
    return lo <= p && hi >= p;
}
