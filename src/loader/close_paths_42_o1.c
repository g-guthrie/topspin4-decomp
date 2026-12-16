/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830009F8[];
extern char lbl_83002358[];
extern char lbl_83084840[];
extern char lbl_835312C4[];
ts4_word fn_83126218(ts4_word, float, float);
ts4_word fn_83156F48(ts4_word, float, ts4_word, ts4_word, ts4_word);
ts4_word fn_831586F8();
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_83114570_83115078();

/* Loader_DLL.xex 0x830B1560: addr lbl_83084840, u16@0x296e, u64@0x18, u64@0x18 */
void fn_830B1560(ts4_word a0, ts4_word a1)
{

    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 10606) = (unsigned short)(ts4_word)(((*(volatile float *)((char *)&a1 + 0)) * (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 44))));
    *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 24) |= ((ts4_u64)1 << 52);
    return;
}

/* Loader_DLL.xex 0x830F6B10: get  */
void fn_830F6B10(ts4_word a0, int a1)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile float *)((char *)(ts4_word)(a0) + 0);
    t3 = *(float *)((char *)(ts4_word)(a0) + 4);
    *(float *)((char *)(ts4_word)(a0) + 0) = (t1 + t2);
    t5 = *(float *)((char *)(ts4_word)(a0) + 8);
    t4 = *(float *)((char *)(ts4_word)(a1) + 4);
    *(float *)((char *)(ts4_word)(a0) + 4) = (t4 + t3);
    *(volatile float *)((char *)(ts4_word)(a0) + 8) = ((*(float *)((char *)(ts4_word)(a1) + 8)) + t5);
    return;
}

/* Loader_DLL.xex 0x83115368: if_call_seq ts4l_if_call_seq_ts4l_msg_ctor_83114570_83115078, u32@0x10, u32@0x18, u32@0x14, u32@0x0, fn_831586F8 */
ts4_word fn_83115368(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t115;
    ts4_word h1;
    ts4_word p16;
    ts4_word p17;
    float t1;
    ts4_word t3;
    ts4_word t8;
    float t9;
    int t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t15;
    ts4_word t4;
    ts4_word t5;
    ts4_word t7;

    t1 = *(float *)lbl_830009F8;
    *(volatile float *)((char *)(ts4_word)(a3) + 4) = t1;
    *(volatile float *)((char *)(ts4_word)(a3) + 0) = t1;
    ts4l_if_call_seq_ts4l_msg_ctor_83114570_83115078((ts4_word)a1, (ts4_word)(a3 + 8), (ts4_word)(a3 + 12));
    t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)t3 == 0 && (ts4_word)a2 != 0) {
        t8 = *(volatile ts4_word *)h1;
        t9 = *(float *)((char *)(ts4_word)(a0) + 8);
        t11 = fn_83156F48((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 12)), t9, (ts4_word)t8, (ts4_word)0, (ts4_word)(a0 + 16));
        p16 = (ts4_word)t11;
        if ((int)t11 >= 0) {
            t12 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
            t13 = *(volatile ts4_word *)h1;
            t115 = (*(ts4_word *)((char *)(ts4_word)((a0 + 16)) + 0));
            t15 = fn_831586F8((ts4_word)t115, (ts4_word)a2, (ts4_word)-1, (ts4_word)t13, (ts4_word)t12, (ts4_word)a3);
            p16 = (ts4_word)t15;
        }
        p17 = (ts4_word)p16;
    } else {
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
        t5 = *(ts4_word *)h1;
        t7 = fn_831586F8((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)((a0 + 16)) + 0)), (ts4_word)a2, (ts4_word)-1, (ts4_word)t5, (ts4_word)t4, (ts4_word)a3);
        p17 = (ts4_word)t7;
    }
    return p17;
}

/* Loader_DLL.xex 0x83122100: if_get  */
ts4_word fn_83122100(ts4_word a0)
{
    ts4_word p4;
    ts4_word p6;
    float t1;
    float t2;
    float t3;

    t2 = *(float *)((char *)(ts4_word)(a0) + 156);
    t3 = *(float *)lbl_83002358;
    t1 = *(float *)((char *)(ts4_word)(a0) + 164);
    if (t2 > (t1 - t3)) {
        p4 = (ts4_word)1;
        if (!(t2 < (t1 + t3))) {
            p4 = (ts4_word)0;
        }
        p6 = (ts4_word)p4;
    } else {
        p6 = (ts4_word)0;
    }
    return (p6 & 0xff);
}

/* Loader_DLL.xex 0x83133BB8: if_call_seq u32@0x28, u32@0xf0, u32@0xf0, u32@0xf0, fn_83126218 */
ts4_word fn_83133BB8(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word t4;
    float t6;
    float t7;
    float t8;
    float t9;
    float t10;
    ts4_word t15;
    float t16;
    float t17;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 48);
    *(volatile float *)h1 = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(volatile float *)((char *)(ts4_word)(a0) + 52) = (*(float *)((char *)(ts4_word)(a1) + 4));
    *(volatile float *)((char *)(ts4_word)(a0) + 56) = (*(float *)((char *)(ts4_word)(a1) + 8));
    t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 40);
    if ((ts4_word)t4 != 0 && (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t4) + 240)) & 0x20) == 32) {
        t6 = *(float *)((char *)(ts4_word)(t4) + 260);
        t7 = *(float *)((char *)(ts4_word)(t4) + 12);
        t8 = *(float *)h1;
        t9 = *(float *)((char *)(ts4_word)(a0) + 52);
        *(volatile float *)h1 = ((t7 / t6) * t8);
        t10 = *(float *)((char *)(ts4_word)(t4) + 264);
        *(volatile float *)((char *)(ts4_word)(a0) + 52) = (((*(float *)((char *)(ts4_word)(t4) + 16)) / t10) * t9);
    }
    t15 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 240);
    t16 = *(float *)((char *)(ts4_word)(a0) + 16);
    t17 = *(float *)((char *)(ts4_word)(a0) + 12);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 240) = (ts4_word)(t15 | 2);
    fn_83126218((ts4_word)a0, t17, t16);
    return 0;
}

/* Loader_DLL.xex 0x8314E340: if_get u32@lbl_835312C4, u32@0x0, u32@0xc0, vcall, u32@0x0, u32@0x8 */
ts4_word fn_8314E340(int a0, ts4_word a1, ts4_word a2)
{
    ts4_word t107;
    ts4_word p8;
    ts4_word t1;
    ts4_word t7;
    ts4_word t4;

    t1 = *(volatile ts4_word *)lbl_835312C4;
    p8 = (ts4_word)t1;
    if (t1) {
        t4 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 0))) + 192))))((ts4_word)t1);
        t107 = (*(ts4_word *)((char *)(ts4_word)(t4) + 0));
        t7 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t107) + 8))))((ts4_word)t4, (ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        p8 = (ts4_word)t7;
    }
    return p8;
}
