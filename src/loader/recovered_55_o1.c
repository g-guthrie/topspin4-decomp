/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_835312F4[];
ts4_word fn_83155040();

/* Loader_DLL.xex 0x83122E60: get  */
void fn_83122E60(ts4_word a0, float f1, ts4_word a2)
{
    float t101;
    float t1;

    t1 = *(volatile float *)((char *)(ts4_word)(a2) + 0);
    t101 = (*(float *)(4 + (char *)(ts4_word)(a2)));
    *(volatile float *)((char *)(ts4_word)(a0) + 0) = (f1 * t1);
    *(float *)((char *)(ts4_word)(a0) + 4) = (t101 * f1);
    return;
}

/* Loader_DLL.xex 0x83155798: loop_call_seq u32@0x4, u32@lbl_835312F4, u32@lbl_835312F4, u32@0x0, fn_83155040, u32@0x18 */
ts4_word fn_83155798(ts4_word a0, int a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t100;
    ts4_word h1;
    ts4_word lv5;
    ts4_word lv4;
    int p10;
    ts4_word p11;
    ts4_word p12;
    ts4_word p18;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    p18 = (ts4_word)a0;
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 0);
    if ((int)a1 >= 0 && (int)a1 < (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 4))) {
        p12 = (ts4_word)a0;
        lv4 = (ts4_word)a0;
        lv5 = (ts4_word)(*(volatile ts4_word *)lbl_835312F4);
        while (0 != (ts4_word)lv5) {
            p10 = (ts4_word)(fn_83155040((ts4_word)lv5, (ts4_word)(*(unsigned short *)((*(ts4_word *)h1) + (char *)(ts4_word)((12 * (int)a1))))));
            p11 = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(lv5) + 24))));
            lv4 = p10;
            p12 = (ts4_word)lv4;
            lv5 = p11;
        }
        *(unsigned short *)((char *)(ts4_word)(((*(ts4_word *)(0 + (char *)(ts4_word)(a0))))) + ((int)a1 * 12)) = (unsigned short)0;
        *(ts4_word *)((char *)(ts4_word)(((12 * (int)a1) + (*(ts4_word *)h1))) + 4) = (ts4_word)0;
        t100 = (*(ts4_word *)h1);
        *(ts4_word *)((char *)(ts4_word)(((t100) + (12 * (int)a1))) + 8) = (ts4_word)0;
        p18 = (ts4_word)p12;
    }
    return p18;
}

/* Loader_DLL.xex 0x83430288: get  */
void fn_83430288(ts4_word a0, int a1)
{
    float t307;
    ts4_word h1;
    float t7;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 0);
    *(float *)h1 = ((*(float *)h1) + ((*(volatile float *)((char *)(ts4_word)(a1) + 0))));
    t7 = *(volatile float *)((char *)(ts4_word)(a0) + 12);
    *(float *)((char *)(ts4_word)(a0) + 4) = ((*(float *)((char *)(ts4_word)(a0) + 4)) + (*(float *)(4 + (char *)(ts4_word)(a1))));
    *(float *)((char *)(ts4_word)(a0) + 8) = ((*(float *)((char *)(ts4_word)(a0) + 8)) + (*(float *)(8 + (char *)(ts4_word)(a1))));
    t307 = (*(float *)((char *)(ts4_word)(a1) + 12));
    *(float *)(12 + (char *)(ts4_word)(a0)) = ((t307) + t7);
    return;
}

/* Loader_DLL.xex 0x83473C70: get  */
void fn_83473C70(ts4_word a0, int a1, float f1)
{
    float t1;
    float t2;
    float t4;
    float t3;

    t1 = *(volatile float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile float *)(4 + (char *)(ts4_word)(a1));
    t3 = *(volatile float *)((char *)(ts4_word)(a1) + 8);
    t4 = *(float *)((char *)(ts4_word)(a1) + 12);
    *(float *)((char *)(ts4_word)(a0) + 0) = (t1 * f1);
    *(float *)((char *)(ts4_word)(a0) + 4) = (f1 * t2);
    *(volatile float *)(8 + (char *)(ts4_word)(a0)) = (f1 * t3);
    *(float *)((char *)(ts4_word)(a0) + 12) = (t4 * f1);
    return;
}
