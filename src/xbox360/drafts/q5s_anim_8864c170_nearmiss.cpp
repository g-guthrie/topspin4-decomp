/* nmo4 2026-12-02: still 2 off (plain and LTCG /Oc). Tried pointer-to-field stores in the PV ctor (first, last, end, p[0..2]), body vs init-list PV ctor, a user Sub() {}, Inner arg via a local, Sub holding a char[0x1c] with the call in the Sub ctor (this and &inner): all 2. */
/* nearmiss: 2 off; addi r3,r11,4 (argument of the inlined member ctor at +0x5c) is scheduled one zero store earlier than in the target (before stw 0x18 instead of after). Member grouping of the 12 pre-call zero stores (8 partitions), base-class split, three inline forms of the +0x5c sub-object ctor, /Oc and LTCG all give the same 2; perm_auto cannot permute a constructor. Vtable of Sub is lbl_880F9574 (out-of-line Sub ctor 0x88600F98). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" void ts4_if_call_seq_lbl_880F90BC_886049F0(void *p);
struct Inner { char b[0x1c]; Inner() { ts4_if_call_seq_lbl_880F90BC_886049F0(this); } };
struct PV { void *first, *last, *end; PV() : first(0), last(0), end(0) {} };
struct Sub {
    virtual void v0();
    Inner inner;
};
struct Obj {
    u32 f0, f4, f8;
    PV v0c, v18;
    u32 f24, f28;
    PV v2c, v38;
    u32 f44, f48, f4c;
    u8 b50, b51; char pad52[0xa];
    Sub sub;               /* +0x5c */
    u32 f7c, f80;          /* +0x7c */
    char pad84[0x10];
    u32 f94;               /* +0x94 */
    char a98[0x80];        /* +0x98 */
    char a118[0x88];       /* +0x118 */
    u64 q1a0;              /* +0x1a0 */
    u64 q1a8;              /* +0x1a8 */
    Obj();
};
Obj::Obj()
{
    f4 = 0; f8 = 0; f7c = 0; f0 = 0; f4c = 0; f24 = 0; f28 = 0;
    f44 = 0; f48 = 0; f80 = 0; f94 = 0; b50 = 0;
    memset(a118, 0, 0x88);
    memset(a98, 0, 0x80);
    b51 = 0;
    q1a8 = 0;
    q1a0 = 0xFFFFFFFFu;
}
