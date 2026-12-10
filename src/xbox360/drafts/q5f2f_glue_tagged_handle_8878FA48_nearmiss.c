/* nearmiss: 4 off (no perm run; not a scheduling miss); 0x8878FA48 build a handle from a formatted name: kind hash -> tag string, format(text, 0x100, lbl_880EE460, tag, *id), handle-from-name into out; unknown kind gives the null handle {0, 0xFFFFF, 0}. All code bytes agree except the frame: target stwu -0x190 with text at r1+0x80, ours -0x160 with text at r1+0x50 (0x30 bytes of untouched locals below the buffer). Same blocker as 88723E38/887759B8 in matching-tips. Tried: C out-pointer, C by-value return, C++ Key(u32) temporaries with operator==, C++ handle with user ctors returned by value (RVO), forceinline tag selector taking the key by value. */
typedef unsigned int u32;
typedef struct Triple { u32 a, b, c; } Triple;
extern const char lbl_880EE444[], lbl_880EE44C[], lbl_880EE454[], lbl_880EE45C[], lbl_880EE460[];
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_if_set_u32_off0_8862BE08(Triple *out, const char *name);

Triple *f(Triple *out, const u32 *id, const u32 *kind)
{
    char text[0x100];
    const char *tag;
    u32 k = *kind;
    if (k == 0xE5791C94) tag = lbl_880EE444;
    else if (k == 0xF5B399AC) tag = lbl_880EE44C;
    else if (k == 0x9912B79F) tag = lbl_880EE454;
    else if (k == 0x2C1C9C51) tag = lbl_880EE45C;
    else {
        out->a = 0;
        out->c = 0;
        out->b = 0xFFFFF;
        return out;
    }
    ts4_format_text(text, 0x100, lbl_880EE460, tag, *id);
    ts4_if_set_u32_off0_8862BE08(out, text);
    return out;
}
