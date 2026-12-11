/* Log channel printf (cont subsystem, Q5S r13). Channel table lbl_88D493D0 (150 x {name, enabled}, count at +0x4B0,
 * init guard lbl_88D498EC bit 0) and sink table lbl_88D498F0 (20 x 0x18 delegates, count at +0x1E0, guard lbl_88D4AB38). */
/* 0x8818A768: when the channel is enabled, formats "[name] " + printf text into a 0x320 buffer (newline-terminated on
 * truncation) and hands it to every registered sink. */
#ifdef _MSC_VER
typedef char *ts4_va_list;
#define TS4_VA_START(ap, v) __va_start(&ap, v)
extern unsigned int strlen(const char *s);
#else
#include <stdarg.h>
#include <string.h>
typedef va_list ts4_va_list;
#define TS4_VA_START(ap, v) va_start(ap, v)
#endif

struct Q5sLogChannelEntry { char *name; unsigned char enabled; unsigned char b5, b6, b7; };
struct Q5sLogChannelTable { struct Q5sLogChannelEntry e[150]; unsigned int count; };
struct Q5sLogChannel { int id; };
struct Q5sLogSink { int f0; int f4, f8, fc; int f10; void (*write)(struct Q5sLogSink *, struct Q5sLogChannel *, int, char *); };
struct Q5sLogSinkTable { struct Q5sLogSink e[20]; int count; };

extern unsigned int lbl_88D498EC;
extern struct Q5sLogChannelTable lbl_88D493D0;
extern unsigned int lbl_88D4AB38;
extern struct Q5sLogSinkTable lbl_88D498F0;
extern void *ts4_copy_bytes(void *d, const void *s, unsigned int n);
extern int ts4_tailcall_fn_885654E8_885655D0(char *dst, unsigned size, const char *fmt, ts4_va_list ap);

static __inline struct Q5sLogChannelTable *channels(void)
{
    unsigned int g = lbl_88D498EC;
    if (!(g & 1)) {
        lbl_88D498EC = g | 1;
        lbl_88D493D0.count = 0;
    }
    return &lbl_88D493D0;
}

static __inline struct Q5sLogSinkTable *sinks(void)
{
    unsigned int g = lbl_88D4AB38;
    if (!(g & 1)) {
        int i;
        lbl_88D4AB38 = g | 1;
        for (i = 0; i < 20; i++) {
            lbl_88D498F0.e[i].f0 = 0;
            lbl_88D498F0.e[i].f10 = 0;
        }
        lbl_88D498F0.count = 0;
    }
    return &lbl_88D498F0;
}

void ts4_log_channel_printf_8818A768(struct Q5sLogChannel *ch, const char *fmt, ...)
{
    char buf[0x320];
    ts4_va_list ap;
    int len, n, i;
    char *p;
    struct Q5sLogSinkTable *s;

    if (!channels()->e[ch->id].enabled)
        return;
    buf[0] = '[';
    len = (int)strlen(channels()->e[ch->id].name);
    ts4_copy_bytes(buf + 1, channels()->e[ch->id].name, len);
    p = buf + 1 + len;
    *p++ = ']';
    *p++ = ' ';
    *p = 0;
    TS4_VA_START(ap, fmt);
    n = 0x31f - (int)strlen(buf);
    if (ts4_tailcall_fn_885654E8_885655D0(p, n, fmt, ap) == -1) {
        p[n - 2] = '\n';
        p[n - 1] = 0;
    }
    s = sinks();
    for (i = 0; i < s->count; i++)
        s->e[i].write(&s->e[i], ch, 0, buf);
}
