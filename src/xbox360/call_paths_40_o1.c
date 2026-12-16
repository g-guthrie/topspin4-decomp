/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88039A20[];
extern char lbl_88B3302C[];
ts4_word fn_883194F0();
ts4_word fn_883E4EC8();
ts4_word fn_8857B778();
void ts4_crt_dosmaperr_88567F48();
ts4_word ts4_tailcall_fn_88315C60_88316068();
ts4_word ts4_tailcall_fn_88582660_8857B840();

/* Swing_DLL.xex 0x883EA4E0: if_call_seq fn_883194F0, fn_883194F0, lbl_88039A20, u32@0x4, u32@lbl_88B3302C, u32@0x4 */
ts4_word fn_883EA4E0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word p14;
    ts4_word loc50[4];
    int t1;
    int t2;
    unsigned short t3;
    ts4_word t6;
    int t8;

    (void)a2;
    t1 = fn_883194F0((ts4_word)a3, (ts4_word)a1, (ts4_word)4, (ts4_word)1, (ts4_word)0);
    p14 = (ts4_word)t1;
    if ((int)t1 == 0) {
        t2 = fn_883194F0((ts4_word)a3, (ts4_word)(ts4_word)&loc50[0], (ts4_word)2, (ts4_word)1, (ts4_word)0);
        p13 = (ts4_word)t2;
        if ((int)t2 == 0) {
            t3 = *(unsigned short *)((char *)loc50 + 0);
            *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)t3;
            t6 = ts4_tailcall_fn_88315C60_88316068((ts4_word)(*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_88B3302C)) + 4)), (ts4_word)((unsigned int)t3 << 2), (ts4_word)(ts4_word)lbl_88039A20, (ts4_word)2730, (ts4_word)0);
            *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)t6;
            if ((int)t6 == 0) {
                p12 = (ts4_word)44;
            } else {
                t8 = fn_883194F0((ts4_word)a3, (ts4_word)t6, (ts4_word)4, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4)), (ts4_word)0);
                p11 = (ts4_word)t8;
                if ((int)t8 == 0) {
                    fn_883E4EC8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 36)), (ts4_word)a1, (ts4_word)a1);
                    p11 = (ts4_word)0;
                }
                p12 = (ts4_word)p11;
            }
            p13 = (ts4_word)p12;
        }
        p14 = (ts4_word)p13;
    }
    return p14;
}

/* Swing_DLL.xex 0x88567748: if_call_seq fn_8857B778, ts4_tailcall_fn_88582660_8857B840, ts4_crt_dosmaperr_88567F48 */
ts4_word fn_88567748(ts4_word a0)
{
    ts4_word p3;
    ts4_word p5;
    int t1;
    ts4_word t2;

    t1 = fn_8857B778((ts4_word)a0);
    if ((int)t1 == 0) {
        t2 = ts4_tailcall_fn_88582660_8857B840();
        p3 = (ts4_word)t2;
    } else {
        p3 = (ts4_word)0;
    }
    if ((ts4_word)p3 != 0) {
        ts4_crt_dosmaperr_88567F48((ts4_word)p3);
        p5 = (ts4_word)-1;
    } else {
        p5 = (ts4_word)0;
    }
    return p5;
}
