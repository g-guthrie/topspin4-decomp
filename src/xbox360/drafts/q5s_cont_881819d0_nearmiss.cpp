/* nearmiss: 127 off (0x214 vs 0x220); blocker: target emits four dead sub-object addi r11 (0x28/0x38/0x48 off r3, 0x58 off r31) from the implicit operator= of quad sub-objects; no member layout tried (plain quads, pairs, bases, user word operator=) reproduces them. Check as ??4Q5sContRec@@QAAAAU0@ABU0@@Z=0x881819D0. */
typedef unsigned char u8;
typedef unsigned int u32;
struct Q5sContRecText;
extern "C" void *ts4_assign_formatted_text(Q5sContRecText *dst, const char *src);
struct Q5sContRecText {
    char *p; u32 len; u32 cap;
    Q5sContRecText &operator=(const Q5sContRecText &o) { ts4_assign_formatted_text(this, o.p); return *this; }
};
struct Q5sContRecQuad { u32 w0, w1, w2, w3; };
struct Q5sContRecQuad7 { u32 w[7]; };
struct Q5sContRec {
    u32 f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    Q5sContRecQuad q28, q38, q48;
    Q5sContRecQuad q58;
    u32 f68, f6c, f70;
    Q5sContRecText t74, t80, t8c;
    u8 b98, b99, b9a, b9b;
    u32 f9c, fa0, fa4, fa8, fac, fb0, fb4, fb8, fbc;
    u8 bc0;
    u32 fc4;
    u8 bc8;
    Q5sContRecText tcc;
    u32 fd8, fdc;
    u8 be0, be1;
    float fe4, fe8;
    u32 fec;
    u8 bf0;
};

/* Swing_DLL.xex 0x881819D0 */
extern "C" Q5sContRec *ts4_record_assign_881819D0(Q5sContRec *d, const Q5sContRec *s)
{
    *d = *s;
    return d;
}
