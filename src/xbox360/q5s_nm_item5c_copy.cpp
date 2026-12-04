/* Swing_DLL.xex 0x88181BF0: copy constructor of the 0x5C vector item used by
 * me_ts4_vector_grow_append_8817EF28.c (implicit member-wise copy; LTCG /Oc).
 * The dead `addi r11,r31,0xc` in the original is the destination of a four-word array member at +0x0C:
 * MSVC sets up the array copy, then unrolls it (four elements; the five-element arrays stay loops). */
#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif
struct Ts4Item5CText;
extern "C" void ts4_assign_formatted_text(Ts4Item5CText *t, const char *s);
struct Ts4Item5CText {
    char *p; char *last; char *end;
    Ts4Item5CText(const Ts4Item5CText &o) { ts4_assign_formatted_text(this, o.p); }
};
struct Ts4Item5C {
    Ts4Item5CText name;          /* +0x00 */
    int a[4];           /* +0x0C */
    int a4, a5;         /* +0x1C */
    int b[5];           /* +0x24 */
    int c[5];           /* +0x38 */
    int d0, d1, d2, d3; /* +0x4C */
};
extern "C" Ts4Item5C *ts4_item_copy_88181BF0(Ts4Item5C *d, const Ts4Item5C *s) { return new (d) Ts4Item5C(*s); }
