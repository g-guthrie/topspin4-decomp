/* nearmiss: 1 off (LTCG /Oc, ??0Item@@QAA@ABU0@@Z=0x88181BF0); the target has a dead `addi r11, r31, 0xc`
 * (dest + 0xC, overwritten at once) before the first array loop. Everything else is identical.
 * Tried: 6 scalars, int[6], int[2][3], P2[3], P3[2], POD/non-POD sub-structs (S6, Head member,
 * Rest/Tail), user loops (fully unrolled), Arr5 wrappers, user copy ctor with r = o.r (memcpy).
 * Blocker: no source shape found that leaves only the dest sub-object address; odds improve once
 * a sister of the 0x5C item type (vector 0x8817EF28 family) shows the real member types at +0xC.
 * Copy ctor of the 0x5C vector item used by me_ts4_vector_grow_append_8817EF28.c. */
#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif
struct Text;
extern "C" void ts4_assign_formatted_text(Text *t, const char *s);
struct Text {
    char *p; char *last; char *end;
    Text(const Text &o) { ts4_assign_formatted_text(this, o.p); }
};
struct Item {
    Text name;          /* +0x00 */
    int a0, a1, a2, a3, a4, a5; /* +0x0C */
    int b[5];           /* +0x24 */
    int c[5];           /* +0x38 */
    int d0, d1, d2, d3; /* +0x4C */
};
extern "C" Item *ts4_item_copy_88181BF0(Item *d, const Item *s) { return new (d) Item(*s); }
