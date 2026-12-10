/* nearmiss: 32 off (plain /Oc; perm not run); blocker: the target frame is 0x40 larger (0x120 vs 0xe0):
 * 0x40 unused bytes sit between the outgoing argument area and the name string (locals at 0xb0/0xc0/0xd0,
 * ours 0x70/0x80/0x90). A dead char[64] local, a by-value clock inline (C and C++ ctor/copy forms) all
 * leave the frame at 0xe0. With the frame fixed about 12 argument-setup scheduling differences remain.
 * Swing_DLL.xex 0x8886D2F0 (rules): builds a stamped name: owner name (or a default), a kind letter
 * ('_' becomes 'M'), the local date/time words and a formatted index. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5Str8 { char *text; u32 len; } Q5Str8;
typedef struct Q5Clock { u32 w[8]; } Q5Clock;
extern void ts4_pool_str8_ctor_8816D1A8(void *p);
extern void fn_8816CAA0(void *self, const char *s);
extern u8 fn_8886BFF0(void *self, Q5Str8 *out);
extern void *ts4_memset(void *dst, int c, u32 n);
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_call_seq_fn_88582018_88885388(Q5Clock *out);
extern void fn_8819BEF0(void *out, const char *fmt, ...);
extern void ts4_destroy_owned_object(void *p);
extern char lbl_880DFEA8[];
extern char lbl_880DFEAC[];
extern char lbl_880DFEB4[];
extern char lbl_880DFEB8[];

void fn_8886D2F0(void *self, void *out, int index, char kind)
{
    Q5Str8 name;
    char num[16];
    Q5Clock now;
    ts4_pool_str8_ctor_8816D1A8(&name);
    if (!fn_8886BFF0(self, &name))
        fn_8816CAA0(&name, lbl_880DFEA8);
    if (kind == '_')
        kind = 'M';
    ts4_memset(num, 0, 16);
    ts4_format_text(num, 16, lbl_880DFEAC, index);
    now.w[0] = 0; now.w[1] = 0; now.w[2] = 0; now.w[3] = 0;
    now.w[4] = 0; now.w[5] = 0; now.w[6] = 0; now.w[7] = 0;
    ts4_call_seq_fn_88582018_88885388(&now);
    fn_8819BEF0(out, lbl_880DFEB8, lbl_880DFEB4, kind, now.w[0], now.w[1], now.w[3], now.w[4],
                now.w[5], now.w[6], name.text, num);
    ts4_destroy_owned_object(name.text);
}
