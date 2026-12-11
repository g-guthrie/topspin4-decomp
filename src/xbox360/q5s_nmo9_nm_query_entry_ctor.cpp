/* Swing_DLL.xex 0x882101A8 (0xFC): constructor of a 0x44-byte entry with three ref-counted strings.
 * Member init: key = 0; name = the allocator's empty string (fn_881519D0()->vt[4]() + 0x10); f10 = 0;
 * triple {0, 0xFFFFF, 0}; f28 = 0; s30/s34 copy-constructed (fn_8818EB10); f38 = arg; f40 = 0.
 * Body: key = *k, name assigned (8819B0C8), then fc, f10, f24 = 2, flag (stack byte), the 12-byte triple passed
 * by value, f20, f28, f2c = 0, b3c = 0. The tenth argument is unused.
 * Match (nmo9 2026-12-02, LTCG /Oc, C++ ctor): the triple's ctor body stores a, c, b in that order; the f10/f24
 * stores go through a volatile view of this, which keeps f10 before f24 (plain stores put f24 first: 3 off).
 * As a C function the member init block schedules the zero stores before the name store (11-14 off). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo9QeSvc { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fc(); virtual char *get(); };
extern "C" Q5sNmo9QeSvc *fn_881519D0(void);
struct Q5sNmo9QeStr;
extern "C" void fn_8818EB10(Q5sNmo9QeStr *out, const Q5sNmo9QeStr *src);
extern "C" void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo9QeStr *dst, const Q5sNmo9QeStr *src);
struct Q5sNmo9QeStr {
    char *p;
    Q5sNmo9QeStr() { p = fn_881519D0()->get() + 0x10; }
    Q5sNmo9QeStr(const Q5sNmo9QeStr &s) { fn_8818EB10(this, &s); }
    Q5sNmo9QeStr &operator=(const Q5sNmo9QeStr &s) { ts4_if_call_seq_u32_off0_8819B0C8(this, &s); return *this; }
};
struct Q5sNmo9QeTriple { u32 a, b, c; Q5sNmo9QeTriple() { a = 0; c = 0; b = 0xFFFFF; } };
struct Q5sNmo9QeObj {
    u32 key;            /* +0x00 */
    u8 flag;            /* +0x04 */
    Q5sNmo9QeStr name;  /* +0x08 */
    u32 fc;             /* +0x0C */
    u32 f10;            /* +0x10 */
    Q5sNmo9QeTriple t;  /* +0x14 */
    u32 f20;            /* +0x20 */
    u32 f24;            /* +0x24 */
    u32 f28;            /* +0x28 */
    u32 f2c;            /* +0x2C */
    Q5sNmo9QeStr s30;   /* +0x30 */
    Q5sNmo9QeStr s34;   /* +0x34 */
    u32 f38;            /* +0x38 */
    u8 b3c;             /* +0x3C */
    u32 f40;            /* +0x40 */
    Q5sNmo9QeObj(const u32 &k, const Q5sNmo9QeStr &n, u32 c, const u32 &a10, u32 a38, const Q5sNmo9QeStr &a30,
                 const Q5sNmo9QeStr &a34, u8 fl, u32 unused, Q5sNmo9QeTriple tt, u32 a20, u32 a28);
};
Q5sNmo9QeObj::Q5sNmo9QeObj(const u32 &k, const Q5sNmo9QeStr &n, u32 c, const u32 &a10, u32 a38, const Q5sNmo9QeStr &a30,
             const Q5sNmo9QeStr &a34, u8 fl, u32 unused, Q5sNmo9QeTriple tt, u32 a20, u32 a28)
    : key(0), f10(0), f28(0), s30(a30), s34(a34), f38(a38), f40(0)
{
    key = k;
    name = n;
    fc = c;
    {
        volatile Q5sNmo9QeObj *v = this;
        v->f10 = a10;
        v->f24 = 2;
    }
    flag = fl;
    t = tt;
    f20 = a20;
    f28 = a28;
    f2c = 0;
    b3c = 0;
    (void)unused;
}
