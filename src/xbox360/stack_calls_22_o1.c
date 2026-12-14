/* Swing_DLL.xex. Contiguous fields reflect the stack offsets in the original. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_880E1DE4[];
void KeQuerySystemTime(ts4_word);
void RtlTimeToTimeFields(ts4_word, ts4_word);
ts4_word fn_8858B1C8();
ts4_word ts4_find_entry_by_name_884278D0();
ts4_word ts4_get_u32_off4_88428AC0();
ts4_word ts4_get_u32_off8_88426140();
ts4_word ts4_if_call_seq_u32_off4_88428890();

/* Swing_DLL.xex 0x88431D40: call_seq lbl_880E1DE4, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off4_88428AC0, ts4_get_u32_off8_88426140, ts4_find_entry_by_name_884278D0 */
ts4_word fn_88431D40(ts4_word a0, int a1)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)a0, (ts4_word)lbl_880E1DE4);
    ts4_find_entry_by_name_884278D0((ts4_word)(ts4_get_u32_off8_88426140((ts4_word)(ts4_get_u32_off4_88428AC0((ts4_word)&frame.loc58[0])))), (ts4_word)a1, (ts4_word)&frame.loc50[0]);
    return (frame.loc50[0]);
}

/* Swing_DLL.xex 0x88582018: call_seq KeQuerySystemTime, fn_8858B1C8, RtlTimeToTimeFields, u16@0x0, u16@0x2, u16@0x4 */
void fn_88582018(ts4_word a0)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[4]; ts4_word loc70[4]; } frame;
    unsigned short t4;
    unsigned short t6;
    ts4_word t5;
    unsigned short t7;
    unsigned short t8;
    unsigned short t9;
    unsigned short t10;
    unsigned short t11;

    KeQuerySystemTime((ts4_word)&frame.loc50[0]);
    fn_8858B1C8((ts4_word)&frame.loc58[0]);
    *(ts4_u64 *)((char *)frame.loc60 + 0) = (ts4_u64)((*(volatile ts4_u64 *)((char *)frame.loc50 + 0)) - (*(ts4_u64 *)((char *)frame.loc58 + 0)));
    RtlTimeToTimeFields((ts4_word)&frame.loc60[0], (ts4_word)&frame.loc70[0]);
    t6 = *(unsigned short *)((char *)frame.loc70 + 14);
    t4 = *(unsigned short *)((char *)frame.loc70 + 0);
    t5 = *(unsigned short *)((char *)frame.loc70 + 2);
    t8 = *(unsigned short *)((char *)frame.loc70 + 6);
    t7 = *(unsigned short *)(4 + (char *)frame.loc70);
    t9 = *(unsigned short *)((char *)frame.loc70 + 8);
    t10 = *(unsigned short *)((char *)frame.loc70 + 10);
    t11 = *(unsigned short *)((char *)frame.loc70 + 12);
    *(unsigned short *)((char *)(ts4_word)(a0) + 0) = (unsigned short)t4;
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 2) = (unsigned short)t5;
    *(unsigned short *)((char *)(ts4_word)(a0) + 4) = (unsigned short)t6;
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)t7;
    *(unsigned short *)((char *)(ts4_word)(a0) + 8) = (unsigned short)t8;
    *(unsigned short *)((char *)(ts4_word)(a0) + 10) = (unsigned short)t9;
    *(unsigned short *)((char *)(ts4_word)(a0) + 12) = (unsigned short)t10;
    *(unsigned short *)((char *)(ts4_word)(a0) + 14) = (unsigned short)t11;
}
