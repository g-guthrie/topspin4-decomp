/* Swing_DLL.xex 0x888E3690 (pub): build the handle of a numbered, kind-tagged name. The kind hash picks a
 * 12-char tag (0xC7EFB4C9, 0xB67D10C7, 0x3DE089AA, 0x4C722DA4 -> lbl_880D9C90/CA0/CB0/CC0; any other kind
 * leaves the tag buffer unset, as the original does); the name is lbl_880D9CD0 + itoa(number) +
 * lbl_880D9D0C + tag + lbl_880D35C4 and the handle is looked up from it (8862C0E8). Plain route.
 * Codegen notes: the copies are memcpy with the intrinsic enabled (the calls stay out of line; the four
 * tail-merged ones set r4, r5, r3 and the 0x39-byte one r3, r4, r5; `#pragma function` gives 2 off);
 * the appends are the strcat intrinsic. */
#ifndef _MSC_VER
#include <string.h>
#else
extern void *memcpy(void *d, const void *s, unsigned int n);
extern char *strcat(char *d, const char *s);
#pragma intrinsic(memcpy)
#pragma intrinsic(strcat)
#endif
typedef unsigned int u32;
typedef struct Q5f2iPnHandle { u32 a, b, c; } Q5f2iPnHandle;
extern const char lbl_880D9C90[], lbl_880D9CA0[], lbl_880D9CB0[], lbl_880D9CC0[], lbl_880D9CD0[], lbl_880D9D0C[], lbl_880D35C4[];
extern char *ts4_crt_itoa_8856BD18(int val, char *buf, int radix);
extern void ts4_if_set_u32_off0_8862C0E8(Q5f2iPnHandle *out, const char *name);
Q5f2iPnHandle *ts4_pub_numbered_kind_handle_888E3690(Q5f2iPnHandle *out, int number, u32 kind);

Q5f2iPnHandle *ts4_pub_numbered_kind_handle_888E3690(Q5f2iPnHandle *out, int number, u32 kind)
{
    char num[0x10];
    char tag[0x40];
    char text[0x200];
    if (kind == 0xC7EFB4C9) memcpy(tag, lbl_880D9C90, 13);
    else if (kind == 0xB67D10C7) memcpy(tag, lbl_880D9CA0, 13);
    else if (kind == 0x3DE089AA) memcpy(tag, lbl_880D9CB0, 13);
    else if (kind == 0x4C722DA4) memcpy(tag, lbl_880D9CC0, 13);
    ts4_crt_itoa_8856BD18(number, num, 10);
    memcpy(text, lbl_880D9CD0, 0x39);
    strcat(text, num);
    strcat(text, lbl_880D9D0C);
    strcat(text, tag);
    strcat(text, lbl_880D35C4);
    ts4_if_set_u32_off0_8862C0E8(out, text);
    return out;
}
