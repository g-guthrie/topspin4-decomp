/* Swing_DLL.xex 0x8823F898 (0x90): uninitialized_fill_n for a 0x2C-byte record with a two-level vtable.
 * Called twice from fn_8822A7A8. Each non-null slot is copy-constructed from *val: the base copy ctor stores the
 * base vtable lbl_880F2480 and copies +0x04..+0x14, then the derived ctor stores lbl_880F2508 and copies
 * +0x18..+0x29. Returns the end pointer.
 * Match (nmo9 2026-12-02, LTCG /Oc; the plain /Oc route matches too): the end pointer must be returned. When the
 * function returns void, MSVC strength-reduces the store base to p+8 (`addi r11,r3,8`, `subic. r8,r11,8` null test),
 * which is 32 off with size 0x94/0x98. C, while/do-while/indexed loops and helper forms all gave the same p+8 shape. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int Q5sNmo9UfSize;
#else
typedef __SIZE_TYPE__ Q5sNmo9UfSize;
#endif
inline void *operator new(Q5sNmo9UfSize, void *p) { return p; }
extern "C" const u8 lbl_880F2480[];
extern "C" const u8 lbl_880F2508[];
struct Q5sNmo9UfBase {
    const void *vt;
    u32 a4, a8, ac;
    u8 b10;
    u32 a14;
    Q5sNmo9UfBase(const Q5sNmo9UfBase &o) { vt = lbl_880F2480; a4 = o.a4; a8 = o.a8; ac = o.ac; b10 = o.b10; a14 = o.a14; }
};
struct Q5sNmo9UfObj : Q5sNmo9UfBase {
    u32 a18, a1c, a20, a24;
    u8 b28, b29;
    Q5sNmo9UfObj(const Q5sNmo9UfObj &o) : Q5sNmo9UfBase(o)
    {
        vt = lbl_880F2508; a18 = o.a18; a1c = o.a1c; a20 = o.a20; a24 = o.a24; b28 = o.b28; b29 = o.b29;
    }
};
extern "C" Q5sNmo9UfObj *ts4_vt_pair_uninit_fill_n_8823F898(Q5sNmo9UfObj *p, u32 n, const Q5sNmo9UfObj &val)
{
    for (; 0 < n; --n, ++p)
        new (p) Q5sNmo9UfObj(val);
    return p;
}
