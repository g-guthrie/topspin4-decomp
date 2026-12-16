/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_880FCB00[];
ts4_word fn_88580EB8();
ts4_word ts4_get_u32_lbl_88D4E11C_88581A90();

/* Swing_DLL.xex 0x889D01A0: if_call_seq lbl_880FCB00, u32@0x0, ts4_get_u32_lbl_88D4E11C_88581A90, fn_88580EB8 */
ts4_word fn_889D01A0(ts4_word a0, ts4_word a1)
{

    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880FCB00;
    if ((int)(a1 & 0x1) != 0) {
        fn_88580EB8((ts4_word)(ts4_get_u32_lbl_88D4E11C_88581A90()), (ts4_word)0, (ts4_word)a0);
    }
    return a0;
}
