/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830009EC[];
extern char lbl_830009F8[];
extern char lbl_830009FC[];
extern char lbl_830024E0[];
extern char lbl_8352C070[];
ts4_word fn_8315DAD8();
ts4_word ts4_if_get_u32_lbl_8352C070_833E4608();
ts4_word ts4l_call_seq_fn_830ECA10_8315E018(ts4_word, float);
void ts4l_fn_8315D9F8(ts4_word, float, float, float);
void ts4l_get_8315DA70(ts4_word, float, float, float);

/* Loader_DLL.xex 0x831265C8: if_call_seq u32@0x84, u32@lbl_8352C070, ts4l_call_seq_fn_830ECA10_8315E018, ts4l_fn_8315D9F8, ts4l_get_8315DA70, fn_8315DAD8 */
ts4_word fn_831265C8(ts4_word a0, float f1, float f2)
{
    struct { ts4_word loc50[16]; ts4_word loc90[16]; ts4_word locd0[20]; } frame;
    ts4_word t1;
    float t3;
    float t6;
    float t7;
    float t10;
    float t11;
    float t15;
    ts4_word t21;
    ts4_word t22;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 132);
    frame.locd0[16] = (ts4_word)(*(volatile ts4_word *)lbl_8352C070);
    if ((ts4_word)(t1 & 0x2) == 2) {
        t3 = *(float *)((char *)(ts4_word)(a0) + 64);
        ts4l_call_seq_fn_830ECA10_8315E018((ts4_word)(ts4_word)&frame.locd0[0], (t3 * ((0.01745329238474369f))));
        t6 = *(float *)((char *)(ts4_word)(a0) + 60);
        t7 = *(float *)((char *)(ts4_word)(a0) + 56);
        ts4l_fn_8315D9F8((ts4_word)(ts4_word)&frame.loc90[0], (*(float *)((char *)(ts4_word)(a0) + 52)), t7, t6);
        t10 = (0.0f);
        t11 = (-0.5f);
        ts4l_get_8315DA70((ts4_word)(ts4_word)&frame.loc50[0], (f1 * t11), (f2 * t11), t10);
        fn_8315DAD8((ts4_word)(a0 + 68), (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc90[0]);
        fn_8315DAD8((ts4_word)(a0 + 68), (ts4_word)(a0 + 68), (ts4_word)(ts4_word)&frame.locd0[0]);
        t15 = (0.5f);
        ts4l_get_8315DA70((ts4_word)(ts4_word)&frame.loc50[0], (f1 * t15), (f2 * t15), t10);
        fn_8315DAD8((ts4_word)(a0 + 68), (ts4_word)(a0 + 68), (ts4_word)(ts4_word)&frame.loc50[0]);
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 132) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 132)) & 0xfffffffd);
    }
    t21 = frame.locd0[16];
    t22 = ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t21);
    return t22;
}
