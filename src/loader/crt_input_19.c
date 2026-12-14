/* Loader_DLL.xex 0x833E2068, formatted input from a string. */
#ifdef _MSC_VER
typedef char *Ts4VaList;
#else
#include <stdarg.h>
typedef va_list Ts4VaList;
#endif
typedef unsigned int u32;
typedef struct Ts4File {
    char *ptr;
    int cnt;
    char *base;
    int flag;
    int file;
    int charbuf;
    int bufsiz;
    int tmpfname;
} Ts4File;
typedef int (*Ts4InputFn)(Ts4File *f, const char *fmt, void *loc, Ts4VaList ap);
#ifdef _MSC_VER
extern unsigned int strlen(const char *);
#else
#include <string.h>
#endif
extern u32 *ts4_if_call_seq_fn_833E8350_833E9F90(void);
extern void ts4l_call_handler_or_break_833E9D50(void);

#ifdef _MSC_VER
__declspec(noinline)
#endif

int fn_833E2068(Ts4InputFn infn, const char *string, const char *format, void *loc, Ts4VaList ap)
{
    Ts4File str = {0};
    u32 len = strlen(string);
    u32 *e;
    if (string == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    if (format == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    str.flag = 0x49;
    str.ptr = str.base = (char *)string;
    str.cnt = len > 0x7FFFFFFFu ? 0x7FFFFFFF : (int)len;
    return infn(&str, format, loc, ap);
}
