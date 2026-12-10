/* Swing_DLL.xex 0x8878FA48: build a handle from a formatted name. The kind hash picks a tag string
 * (0xE5791C94, 0xF5B399AC, 0x9912B79F, 0x2C1C9C51 -> lbl_880EE444/4C/54/5C), the name is
 * format(lbl_880EE460, tag, *id) and the handle is looked up from it (8862BE08); any other kind gives the
 * null handle {0, 0xFFFFF, 0} (written a, c, b).
 * Frame note: the original reserves 0x30 untouched bytes below the 256-byte text buffer (buffer at r1+0x80,
 * frame 0x190). Only the frame layout shows them; they are modelled as an untouched `head` member of the
 * local buffer object (matching-tips "Stack locals" rule). Their real type is unknown. */
typedef unsigned int u32;
typedef struct Q5f2fHandle { u32 a, b, c; } Q5f2fHandle;
extern const char lbl_880EE444[], lbl_880EE44C[], lbl_880EE454[], lbl_880EE45C[], lbl_880EE460[];
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_if_set_u32_off0_8862BE08(Q5f2fHandle *out, const char *name);

Q5f2fHandle *ts4_glue_tagged_handle_8878FA48(Q5f2fHandle *out, const u32 *id, const u32 *kind);

Q5f2fHandle *ts4_glue_tagged_handle_8878FA48(Q5f2fHandle *out, const u32 *id, const u32 *kind)
{
    struct { char head[0x30]; char text[0x100]; } tb;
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
    ts4_format_text(tb.text, 0x100, lbl_880EE460, tag, *id);
    ts4_if_set_u32_off0_8862BE08(out, tb.text);
    return out;
}
