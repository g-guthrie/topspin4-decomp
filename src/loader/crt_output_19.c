/* Statically linked MSVC CRT: vsprintf and _vsnprintf. */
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
extern u32 *ts4_if_call_seq_fn_833E8350_833E9F90(void);
extern void ts4l_call_handler_or_break_833E9D50(void);
extern int fn_833EA5D8(Ts4File *f, const char *fmt, void *loc, void *ap);
extern int ts4l_crt_flsbuf_833E8F20(int ch, Ts4File *f);

int fn_833E6748(char *string, u32 count, const char *format, void *loc, void *ap)
{
    Ts4File str = {0};
    int retval;
    u32 *e;
    if (format == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    if (count != 0 && string == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    str.cnt = count > 0x7FFFFFFFu ? 0x7FFFFFFF : (int)count;
    str.flag = 0x42;
    str.ptr = str.base = string;
    retval = fn_833EA5D8(&str, format, loc, ap);
    if (string != 0) {
        if (--str.cnt >= 0)
            *str.ptr++ = 0;
        else
            ts4l_crt_flsbuf_833E8F20(0, &str);
    }
    return retval;
}

int fn_833EB108(char *string, const char *format, void *loc, void *ap)
{
    Ts4File str = {0};
    int retval;
    u32 *e;
    if (format == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    if (string == 0) {
        e = ts4_if_call_seq_fn_833E8350_833E9F90();
        *e = 22;
        ts4l_call_handler_or_break_833E9D50();
        return -1;
    }
    str.flag = 0x42;
    str.ptr = str.base = string;
    str.cnt = 0x7FFFFFFF;
    retval = fn_833EA5D8(&str, format, loc, ap);
    if (--str.cnt >= 0)
        *str.ptr++ = 0;
    else
        ts4l_crt_flsbuf_833E8F20(0, &str);
    return retval;
}

void fn_833EDC08(char ch, Ts4File *f, int *pnum)
{
    int r;
    if (!(f->flag & 0x40) || f->base != 0) {
        if (--f->cnt >= 0)
            r = (unsigned char)(*f->ptr++ = ch);
        else
            r = ts4l_crt_flsbuf_833E8F20((int)ch, f);
        if (r == -1) {
            *pnum = -1;
            return;
        }
    }
    ++*pnum;
}

void fn_833EDCF0(const char *string, int len, Ts4File *f, int *pnum)
{
    int save_errno = *(int *)ts4_if_call_seq_fn_833E8350_833E9F90();
    if ((f->flag & 0x40) && f->base == 0) {
        *pnum += len;
        return;
    }
    *ts4_if_call_seq_fn_833E8350_833E9F90() = 0;
    while (len-- > 0) {
        fn_833EDC08(*string++, f, pnum);
        if (*pnum == -1) {
            if (*(int *)ts4_if_call_seq_fn_833E8350_833E9F90() == 42)
                fn_833EDC08('?', f, pnum);
            else
                break;
        }
    }
    if (*(int *)ts4_if_call_seq_fn_833E8350_833E9F90() == 0)
        *ts4_if_call_seq_fn_833E8350_833E9F90() = save_errno;
}
