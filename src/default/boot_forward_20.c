/* default.xex. Direct forwarding entries and conditional startup reset. */
typedef unsigned long ts4_word;

extern char lbl_82030DD8[];
extern ts4_word fn_82013B00(ts4_word);
extern ts4_word ts4d_if_call_seq_lbl_82030F78_82024D88(ts4_word);
extern ts4_word fn_82027AB8(ts4_word, ts4_word);
extern void KeQuerySystemTime(void *);
extern ts4_word ts4d_dispatch_once_82016970(ts4_word);
extern ts4_word fn_82029128(ts4_word);

void fn_820153A0(ts4_word reason)
{
    if (!reason) {
        fn_82013B00(reason);
        *(ts4_word *)(lbl_82030DD8 + 248) = 0;
    }
}

ts4_word fn_82025520(ts4_word value)
{
    return ts4d_if_call_seq_lbl_82030F78_82024D88(value);
}

ts4_word fn_820259C0(ts4_word value)
{
    return fn_82027AB8(value, 0);
}

void fn_82025A08(void *time)
{
    KeQuerySystemTime(time);
}

ts4_word fn_82028330(ts4_word value)
{
    return ts4d_dispatch_once_82016970(value);
}

ts4_word fn_820291D8(ts4_word value)
{
    return fn_82029128(value);
}
