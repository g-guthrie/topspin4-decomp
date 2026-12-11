/* Q5S r7 shot: reset the four 0x44-byte slots that are not busy (Swing_DLL.xex 0x8866FDD0, MATCH /Oc).
 * Each slot zeroes three counters and clears four vectors with vector-style clear() == erase(begin(), end()):
 * the erase copy(end(), _Mylast, begin()) argument order is what loads last before first. */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#define Q5S_R7_FI __forceinline
#else
typedef unsigned long long u64;
#define Q5S_R7_FI inline
#endif
extern "C" void *fn_88562DC0(void *dst, void *src, u32 n);
struct Q5sR7PtrVec {
    char *first; char *last;
    static Q5S_R7_FI char *ucopy(char *f, char *l, char *d)
    { if (f == l) return d; u32 n = (u32)(l - f); d = (char *)fn_88562DC0(d, f, n); return d + n; }
    char *begin() { return first; }
    char *end() { return last; }
    Q5S_R7_FI char *erase(char *f, char *l) { char *p = ucopy(l, end(), f); last = p; return f; }
    Q5S_R7_FI void clear() { erase(begin(), end()); }
};
struct Q5sR7PairVec {
    u64 *first; u64 *last;
    static Q5S_R7_FI u64 *ucopy(u64 *f, u64 *l, u64 *d)
    { int n; for (n = l - f; n > 0; n--) *d++ = *f++; return d; }
    u64 *begin() { return first; }
    u64 *end() { return last; }
    Q5S_R7_FI u64 *erase(u64 *f, u64 *l) { u64 *p = ucopy(l, end(), f); last = p; return f; }
    Q5S_R7_FI void clear() { erase(begin(), end()); }
};
struct Q5sR7SlotLists { Q5sR7PtrVec items; char p08[4]; Q5sR7PairVec spans; char p14[4]; Q5sR7PairVec marks; char p20[4];
    Q5S_R7_FI void clear() { items.clear(); spans.clear(); marks.clear(); } };
struct Q5sR7ShotSlot {
    char p0[4]; unsigned char *busy; int a; int b; int c; Q5sR7SlotLists lists; Q5sR7PtrVec v38; char p40[4];
};
struct Q5sR7ShotSlots { char p0[4]; int count; Q5sR7ShotSlot slot[4]; void reset(); };
void Q5sR7ShotSlots::reset()
{
    for (int i = 0; i < 4; i++) {
        Q5sR7ShotSlot *sl = &slot[i];
        if (sl->busy && *sl->busy) continue;
        sl->a = 0; sl->b = 0; sl->c = 0;
        sl->v38.clear();
        sl->lists.clear();
    }
    count = 0;
}
