/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word ObDereferenceObject();
ts4_word XMsgStartIORequest();
ts4_word XamSessionRefObjByHandle();
ts4_word fn_88582660();

/* Swing_DLL.xex 0x884F11D8: if_call_seq XamSessionRefObjByHandle, XMsgStartIORequest, fn_88582660, ObDereferenceObject */
ts4_word fn_884F11D8(ts4_word a0, ts4_word a1, int a2, ts4_word a3)
{
    struct { ts4_word loc50[4]; ts4_word loc60[6]; } frame;
    ts4_word p6;
    int p12;
    ts4_word p8;

    int t3;
    ts4_word t1;

    t1 = XamSessionRefObjByHandle((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
    p12 = (ts4_word)t1;
    if (0 == (int)t1) {
        frame.loc60[1] = (ts4_word)a1;
        frame.loc60[2] = (ts4_word)a2;
        frame.loc60[3] = (ts4_word)0;
        frame.loc60[0] = (ts4_word)(frame.loc50[0]);
        frame.loc60[4] = (ts4_word)0;
        t3 = XMsgStartIORequest((ts4_word)251, (ts4_word)(19 | (720896)), (ts4_word)a3, (ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)20);
        if (0 > (int)t3) {
            p8 = (ts4_word)1627;
        } else {
            if (0 == (ts4_word)a3) {
                p6 = (ts4_word)(((fn_88582660((ts4_word)t3)) != 0) ? 1627 : 0);
            } else {
                p6 = (ts4_word)997;
            }
            p8 = (ts4_word)p6;
        }
        p12 = (ts4_word)p8;
        ObDereferenceObject((ts4_word)(frame.loc50[0]));
    }
    return p12;
}
