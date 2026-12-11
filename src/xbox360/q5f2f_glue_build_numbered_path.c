/* Swing_DLL.xex 0x888429E8: build a path into a 512-byte small string: root (lbl_880DFC98) + a directory
 * chosen by kind (0xF5BF4F97: the 0x12-char lbl_880E10A4, else the 0x14-char lbl_880E10B8) + the number
 * formatted with lbl_880D312C + the 4-char suffix lbl_880D3BA0.
 * Frame note: the original reserves 0x20 untouched bytes below the 16-byte number buffer (buffer at r1+0x70,
 * frame 0x2b0). Only the frame layout shows them; they are modelled as an untouched `head` member of the
 * local buffer object (matching-tips "Stack locals" rule). Their real type is unknown.
 * (int)strlen gives the original's `clrrwi r11,r11,0`. */
#ifndef _MSC_VER
#include <string.h>
#else
unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#endif
typedef unsigned int u32;
typedef struct Q5f2fStr512 { char *first; char *last; char buf[0x200]; char *limit; } Q5f2fStr512;
extern const char lbl_880DFC98[], lbl_880E10A4[], lbl_880E10B8[], lbl_880D312C[], lbl_880D3BA0[];
extern Q5f2fStr512 *ts4_small_string512_from_cstr_88180070(Q5f2fStr512 *self, const char *s);
extern void ts4_byte_string_assign_881A52D8(Q5f2fStr512 *dst, const Q5f2fStr512 *src);
extern void ts4_fixed_string_append_88186AB8(Q5f2fStr512 *self, const char *from, const char *to);
extern void *ts4_memset(void *d, int c, u32 n);
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);

void ts4_glue_build_numbered_path_888429E8(u32 kind, u32 number, Q5f2fStr512 *out);

void ts4_glue_build_numbered_path_888429E8(u32 kind, u32 number, Q5f2fStr512 *out)
{
    Q5f2fStr512 root;
    struct { char head[0x20]; char text[0x10]; } nb;
    ts4_small_string512_from_cstr_88180070(&root, lbl_880DFC98);
    ts4_byte_string_assign_881A52D8(out, &root);
    if (kind == 0xF5BF4F97)
        ts4_fixed_string_append_88186AB8(out, lbl_880E10A4, lbl_880E10A4 + 0x12);
    else
        ts4_fixed_string_append_88186AB8(out, lbl_880E10B8, lbl_880E10B8 + 0x14);
    ts4_memset(nb.text, 0, 0x10);
    ts4_format_text(nb.text, 0x10, lbl_880D312C, number);
    {
        const char *e = nb.text + (int)strlen(nb.text);
        if (nb.text != e)
            ts4_fixed_string_append_88186AB8(out, nb.text, e);
    }
    ts4_fixed_string_append_88186AB8(out, lbl_880D3BA0, lbl_880D3BA0 + 4);
}
