/* Q5 F1l: Swing_DLL.xex 0x881C5D08 (0x130): build an escaped narrow copy of a wide string. Optional opening and
 * closing quote; '"' and '\\' come from the escape table, printable 8-bit characters are appended as is, and
 * everything else is formatted through the numeric escape format. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifdef _MSC_VER
#pragma warning(disable : 4190)
#endif
struct Q5f1lEscMgr { virtual void v0(); virtual void v4(); virtual void v8(); virtual void vc(); virtual char *nil(); };
struct Q5f1lEscStr;
extern "C" {
extern char lbl_880E1924[];
extern char lbl_880E1928[];
extern char lbl_880E1930[];
extern char lbl_880D2EFC[];
Q5f1lEscMgr *fn_881519D0(void);
void ts4_loop_call_seq_u8_off0_8819B1A8(Q5f1lEscStr *s, const char *text);
char *ts4_string_get_buffer_8819B5F8(Q5f1lEscStr *s, int n);
int ts4_addr_lbl_88C317A0_885678B0(int c);
int fn_885635D0(char *out, const char *fmt, ...);
}
struct Q5f1lEscStr {
    char *data;
    Q5f1lEscStr() { data = fn_881519D0()->nil() + 0x10; }
    Q5f1lEscStr(const Q5f1lEscStr &);
    int length() const { return ((const int *)data)[-3]; }
    void append(const char *t) { ts4_loop_call_seq_u8_off0_8819B1A8(this, t); }
    void push(char c)
    {
        int n = length();
        int m = n + 1;
        char *b = ts4_string_get_buffer_8819B5F8(this, m);
        b[n] = c;
        ((int *)data)[-3] = m;
        data[m] = 0;
    }
};
struct Q5f1lEscWStr {
    u16 *data;
    int length() const { return ((const int *)data)[-3]; }
};
extern "C" Q5f1lEscStr ts4_wstr_escape_881C5D08(const Q5f1lEscWStr &in, bool quote)
{
    Q5f1lEscStr out;
    const u16 *p = in.data;
    u32 n = (u32)in.length();
    char buf[0x10];
    if (quote)
        out.append(lbl_880E1924);
    while (n != 0) {
        u16 c = *p;
        n--;
        if (c == '"' || c == '\\') {
            out.append(lbl_880D2EFC + c);
        } else if (c < 0x100 && ts4_addr_lbl_88C317A0_885678B0((u8)c)) {
            out.push((char)*p);
        } else {
            fn_885635D0(buf, lbl_880E1928, *p);
            out.append(buf);
        }
        p++;
    }
    if (quote)
        out.append(lbl_880E1930);
    return out;
}
