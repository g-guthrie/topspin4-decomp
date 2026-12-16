/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88001A20[];
extern char lbl_88001A68[];
extern char lbl_880B4540[];
extern char lbl_880B4598[];
extern char lbl_880B7B30[];
extern char lbl_880B9788[];
extern char lbl_880B9804[];
extern char lbl_880B98C8[];
extern char lbl_88C42CC8[];
ts4_word fn_885DC838(ts4_word, ts4_word, ...);
ts4_word fn_885DD4C8(ts4_word, ts4_word, float);
ts4_word ts4_if_call_seq_u32_off44_885DCD38();
float ts4_if_call_seq_u32_off44_885DD0D8();

/* Swing_DLL.xex 0x885E0718: if_addr lbl_880B4540, lbl_880B9788, lbl_880B4598, fn_885DC838, ts4_if_call_seq_u32_off44_885DCD38, ts4_if_call_seq_u32_off44_885DD0D8 */
ts4_word fn_885E0718(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p19;
    ts4_word loc50[8];
    ts4_word t3;
    float t7;
    float t8;
    float t9;
    float t4;
    float t5;
    ts4_word t17;
    ts4_word t18;

    (void)a1;
    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)3800);
    }
    t3 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)165);
    if ((ts4_word)t3 == 3) {
        t7 = ts4_if_call_seq_u32_off44_885DD0D8((ts4_word)a0, (ts4_word)166);
        t8 = ts4_if_call_seq_u32_off44_885DD0D8((ts4_word)a0, (ts4_word)167);
        t9 = *(float *)lbl_88001A20;
        if ((t8 - t7) == t9) {
            *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)((2139029504) | 65535);
        } else {
            *(float *)((char *)(ts4_word)(a2) + 0) = ((*(float *)lbl_88001A68) / (t8 - t7));
        }
    } else {
        t4 = ts4_if_call_seq_u32_off44_885DD0D8((ts4_word)a0, (ts4_word)168);
        t5 = *(float *)lbl_880B7B30;
        *(float *)((char *)(ts4_word)(a2) + 0) = ((*(float *)lbl_88001A68) / (t5 / t4));
    }
    t17 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)170);
    p19 = (ts4_word)t17;
    if ((ts4_word)t17 != 1) {
        t18 = fn_885DC838((ts4_word)0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B98C8, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)3827);
        p19 = (ts4_word)t18;
    }
    if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
        fn_885DD4C8((ts4_word)p19, (ts4_word)(ts4_word)&loc50[0], (*(float *)((char *)(ts4_word)(a2) + 0)));
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9804, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 108)), (ts4_word)27, (ts4_word)(ts4_word)&loc50[0]);
    }
    return 1;
}
