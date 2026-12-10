/* Swing_DLL.xex 0x88852498: build the prefixed name for `text` (8884F438: fixed prefix + text), widen it and
 * store up to 64 wide characters into the target's display buffer at +0x288 (cleared first; copied only when
 * shorter than 64). Sister of fn_888412B0 (me_ts4_set_wide_display_name_888412B0.c), which joins two fields. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
#else
#include <string.h>
#endif
typedef struct Q5f2fWideStr { u16 *first; u16 *last; u16 *end; } Q5f2fWideStr;
typedef struct Q5f2fPoolStr { char *first; char *last; char *end; void *alloc; } Q5f2fPoolStr;
typedef struct Q5f2fNameTarget { u8 pad000[0x288]; u16 display[0x40]; } Q5f2fNameTarget;
extern void ts4_pool_str8_ctor_8816D1A8(Q5f2fPoolStr *s);
extern void ts4_name_prefix_8884F438(Q5f2fPoolStr *out, const char *text);
extern void ts4_utf8_to_wide_88608150(const char *src, u16 *dst, int count);
extern void ts4_wstr_ctor_cstr_881AB4F0(Q5f2fWideStr *s, const u16 *text);
extern void *ts4_memset(void *d, int c, u32 n);
extern void ts4_destroy_owned_object(void *p);

void ts4_set_prefixed_wide_name_88852498(const char *text, Q5f2fNameTarget *dst);

void ts4_set_prefixed_wide_name_88852498(const char *text, Q5f2fNameTarget *dst)
{
    Q5f2fPoolStr name;
    u16 wide[0x40];
    Q5f2fWideStr str;
    u32 len;
    ts4_pool_str8_ctor_8816D1A8(&name);
    ts4_name_prefix_8884F438(&name, text);
    ts4_utf8_to_wide_88608150(name.first, wide, 0x40);
    ts4_wstr_ctor_cstr_881AB4F0(&str, wide);
    ts4_memset(dst->display, 0, 0x80);
    len = str.last - str.first;
    if (len < 0x40)
        memcpy(dst->display, wide, len * 2);
    ts4_destroy_owned_object(str.first);
    ts4_destroy_owned_object(name.first);
}
