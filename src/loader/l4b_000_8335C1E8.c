/* Loader_DLL.xex 0x8335C1E8-0x8349EE88, executable version 0.0.0.3.
   Small accessor / call-sequence functions generated from the original
   control flow; parameters are untyped words and fields are byte offsets. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4l_u64;
typedef __int64 ts4l_s64;
#else
typedef unsigned long long ts4l_u64;
typedef long long ts4l_s64;
#endif
typedef unsigned long ts4l_word;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

extern char fn_833939C0[];
extern char fn_83393AB0[];
extern char fn_83393B00[];
extern char fn_833943F8[];
extern char fn_83394BE0[];
extern char fn_83395448[];
extern char fn_83395548[];
extern char fn_833A25C8[];
extern char fn_833A28C8[];
extern char fn_833A29D8[];
extern char fn_833A2B08[];
extern char fn_833A3350[];
extern char fn_833BF110[];
extern char fn_833C4190[];
extern char fn_833C42A8[];
extern char fn_833C4650[];
extern char fn_833C4810[];
extern char fn_833C49D0[];
extern char ts4l_jpeg_consume_markers_8344CDF8[];
extern char fn_83456300[];
extern char fn_83456398[];
extern char fn_83456430[];
extern char fn_834568E8[];
extern char fn_83456990[];
extern char fn_8345A060[];
extern char fn_8349DA28[];
extern char fn_8349DBB0[];
extern char lbl_83050DD8[];
extern char lbl_830522D0[];
extern char lbl_83056040[];
extern char lbl_8306EFB0[];
extern char lbl_8306F7D0[];
extern char lbl_830751C4[];
extern char lbl_830751E0[];
extern char lbl_830752E0[];
extern char lbl_83084B28[];
extern char lbl_83084B80[];
extern char lbl_83084C60[];
extern char lbl_83084C80[];
extern char lbl_83084CA8[];
extern char lbl_83084CD4[];
extern char lbl_830856E4[];
extern char lbl_83085860[];
extern char lbl_830858E0[];
extern char lbl_830858F8[];
extern char lbl_83085988[];
extern char lbl_8308599C[];
extern char lbl_830859CC[];
extern char lbl_830859DC[];
extern char lbl_830859F4[];
extern char lbl_83085A18[];
extern char lbl_83085A40[];
extern char lbl_83085DFC[];
extern char lbl_83085E40[];
extern char lbl_83085E48[];
extern char lbl_83085E4C[];
extern char lbl_83085E50[];
extern char lbl_83085E58[];
extern char lbl_83085E60[];
extern char lbl_83085E64[];
extern char lbl_83085E78[];
extern char lbl_83085E9C[];
extern char lbl_83085ED4[];
extern char lbl_83085F20[];
extern char lbl_83086AC0[];
extern char lbl_8352C230[];
extern char lbl_8352F688[];
extern char lbl_83542B34[];
extern char lbl_83542B38[];
extern char lbl_83542B40[];
extern char lbl_83542B44[];
extern char lbl_83542B48[];
extern char lbl_83542B4C[];
extern char lbl_83542B60[];
extern char lbl_83542B64[];
extern char lbl_83542B84[];
extern char lbl_83542B88[];
extern char lbl_83542B8C[];
extern char lbl_83542BBC[];
extern char lbl_83542BE8[];
extern char lbl_83542BF0[];
extern char lbl_83542C18[];
extern char lbl_83542C1C[];
extern char lbl_83542C20[];
extern char lbl_83542C24[];
extern char lbl_83542C28[];
extern char lbl_83542C4C[];
extern char lbl_83542C50[];
extern char lbl_83542C94[];
extern char lbl_83542C98[];
extern char lbl_83542CAC[];
extern char lbl_83542CB0[];
extern char lbl_83542CC0[];
extern char lbl_83542CE0[];
extern char lbl_83542CE4[];
extern char lbl_83543628[];
extern char lbl_8354362C[];
extern char lbl_83543630[];
extern char lbl_83543634[];
extern char lbl_83543638[];
extern char lbl_8354363C[];
extern char lbl_83543640[];
extern char lbl_83543644[];
extern char lbl_83543648[];
extern char lbl_8354364C[];
extern char lbl_83543650[];
extern char lbl_83543654[];
extern char lbl_83543658[];
extern char lbl_835437BC[];
extern char lbl_835437C0[];
extern char lbl_835437D0[];
extern char lbl_835437D4[];
extern char lbl_835437D8[];
extern char lbl_835437DC[];
extern char lbl_83543A14[];
extern char lbl_835446D8[];
extern char lbl_83544EB8[];
extern char lbl_83544EBC[];
extern char lbl_83544EC0[];
extern char lbl_83544EC4[];
extern char lbl_83544EC8[];
extern char lbl_83544F18[];
extern char lbl_8354BA98[];
extern char lbl_8354BA9C[];
ts4l_word KeTlsFree();
ts4l_word RtlInitAnsiString();
ts4l_word RtlNtStatusToDosError();
ts4l_word fn_830A0210();
ts4l_word ts4l_if_call_seq_u32_off0_830A1C78();
ts4l_word fn_830A3590();
ts4l_word fn_830A5410();
ts4l_word ts4l_if_atomic_interlocked_dec_830AAAE8();
ts4l_word fn_830AACF0();
ts4l_word fn_830AB730();
ts4l_word fn_830AE238();
ts4l_word ts4l_if_atomic_interlocked_dec_830AF1B8();
ts4l_word fn_830B0108();
ts4l_word fn_830B95A8();
ts4l_word fn_830C1E70();
ts4l_word fn_830FF250();
ts4l_word fn_830FFB68();
ts4l_word fn_83109390();
ts4l_word fn_8310D380();
ts4l_word fn_83112B88();
ts4l_word fn_831137A0();
ts4l_word fn_83116BE8();
ts4l_word fn_83119490();
ts4l_word fn_83119C60();
ts4l_word fn_8311E1C8();
ts4l_word fn_8311E240();
ts4l_word fn_8311E288();
ts4l_word fn_8311F9F8();
ts4l_word fn_8311FCF0();
ts4l_word fn_8314DB70();
ts4l_word fn_8314DB98();
ts4l_word fn_8314DC00();
ts4l_word fn_8321CB30();
ts4l_word fn_8321D5F8();
ts4l_word fn_8321DCF0();
ts4l_word fn_832863B0();
ts4l_word fn_832F9DB0();
ts4l_word fn_832F9F60();
ts4l_word fn_832FA130();
ts4l_word fn_832FA240();
ts4l_word fn_83353240();
ts4l_word fn_83353280();
ts4l_word ts4l_get_u32_off47fc_83353CD0();
ts4l_word fn_83353CF8();
ts4l_word fn_83353D00();
ts4l_word fn_83353D70();
ts4l_word fn_83354318();
ts4l_word fn_83354340();
ts4l_word fn_8336F3A0();
ts4l_word fn_833A2D00();
ts4l_word fn_833B5D58();
ts4l_word fn_833B6450();
ts4l_word fn_833C0E30();
ts4l_word fn_833C5288();
ts4l_word fn_833C6580();
ts4l_word fn_833D2440();
ts4l_word fn_833D2460();
ts4l_word fn_833D28F0();
ts4l_word fn_833D2E70();
ts4l_word fn_833D3400();
ts4l_word fn_833D3840();
ts4l_word fn_833D3930();
ts4l_word fn_833D3EB0();
ts4l_word fn_833D4000();
ts4l_word fn_833D40B0();
ts4l_word fn_833D42A0();
ts4l_word fn_833D4408();
ts4l_word fn_833D47F0();
ts4l_word fn_833D4940();
ts4l_word fn_833D49F0();
ts4l_word fn_833D4BE0();
ts4l_word fn_833D4D30();
ts4l_word fn_833D4DE0();
ts4l_word fn_833D5030();
ts4l_word fn_833D54A0();
ts4l_word fn_833D55B0();
ts4l_word fn_833D6380();
ts4l_word fn_833D7A08();
ts4l_word fn_833DA808();
ts4l_word fn_833DB8A8();
ts4l_word fn_833DBCE0();
ts4l_word fn_833DBDB8();
ts4l_word fn_833DEBD8();
ts4l_word fn_833E0850();
ts4l_word fn_833E0AB0();
ts4l_word fn_833E0E88();
ts4l_word fn_833E1758();
ts4l_word fn_833E1938();
ts4l_word fn_833E1C00();
ts4l_word fn_833E3028();
ts4l_word fn_833E3A30();
ts4l_word fn_833E51C0();
ts4l_word fn_833E9E70();
ts4l_word ts4l_crt_cftoe_833F1F08();
ts4l_word fn_833F2000();
ts4l_word ts4l_crt_cftof_833F25C8();
ts4l_word ts4l_crt_cftog_833F26A0();
ts4l_word fn_833F8E58();
ts4l_word fn_833F8EC8();
ts4l_word ts4l_if_call_seq_lbl_8352CA10_833F9160();
ts4l_word fn_83400F20();
ts4l_word fn_83407480();
ts4l_word fn_8340A360();
ts4l_word fn_8340AA20();
ts4l_word fn_8340AED8();
ts4l_word fn_8340BE68();
ts4l_word fn_8340CE50();
ts4l_word fn_8340CE98();
ts4l_word fn_8340CEF0();
ts4l_word fn_8340D0A0();
ts4l_word fn_8340D0D8();
ts4l_word fn_8340D1C8();
ts4l_word fn_8340D710();
ts4l_word ts4l_if_tail_fn_83413AE8_8340D830();
ts4l_word fn_8340F288();
ts4l_word fn_83410140();
ts4l_word fn_83422A60();
ts4l_word fn_83422B28();
ts4l_word fn_83423158();
ts4l_word fn_83423FA0();
ts4l_word fn_8342AF50();
ts4l_word ts4l_png2_png_format_buffer_8343FC58();
ts4l_word fn_834400B0();
ts4l_word fn_834404D8();
ts4l_word fn_83443FF8();
ts4l_word fn_83445FC0();
ts4l_word fn_8344C628();
ts4l_word ts4l_jpeg_per_scan_setup_8344CAC0();
ts4l_word ts4l_jpeg_latch_quant_tables_8344CCB0();
ts4l_word fn_8344D070();
ts4l_word fn_8344E298();
ts4l_word fn_8344E300();
ts4l_word fn_8344EFB0();
ts4l_word fn_8344FD18();
ts4l_word fn_8344FE30();
ts4l_word fn_83450460();
ts4l_word fn_83456278();
ts4l_word fn_834565E0();
ts4l_word ts4l_ex8_emit_bits_8345CED8();
ts4l_word ts4l_ex8_emit_bits_8345E408();
ts4l_word ts4l_ex8_emit_eobrun_8345E788();
ts4l_word fn_8346BD78();
ts4l_word fn_8346DB30();
ts4l_word fn_8346DE20();
ts4l_word fn_8346E100();
ts4l_word fn_8346F260();
ts4l_word fn_83471298();
ts4l_word fn_83488A70();
ts4l_word fn_83488AE0();
ts4l_word fn_83488B18();
ts4l_word fn_83488B50();
ts4l_word fn_83488BE8();
ts4l_word fn_83488D10();
ts4l_word fn_83488ED8();
ts4l_word fn_83489908();
ts4l_word fn_8348B8D8();
ts4l_word fn_8348BBD8();
ts4l_word fn_8348C2E0();
ts4l_word fn_8348CDB8();
ts4l_word fn_8348D2C8();
ts4l_word fn_8348D9F0();
ts4l_word fn_8348E990();
ts4l_word fn_8348FA40();
ts4l_word fn_83492080();

/* Loader_DLL.xex 0x8335C1E8: if_call_seq u32@0x80, fn_832863B0, u32@0x80, u32@0x7c, fn_832863B0, u32@0x7c */
ts4l_word ts4l_if_call_seq_u32_off80_8335C1E8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t5;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 128);
    if ((ts4l_word)t1 != 0) {
        fn_832863B0((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 128) = (ts4l_word)0;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 124);
    p6 = (ts4l_word)t4;
    if ((ts4l_word)t4 != 0) {
        t5 = fn_832863B0((ts4l_word)t4);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 124) = (ts4l_word)0;
        p6 = (ts4l_word)t5;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 64) = (ts4l_word)1;
    return p6;
}

/* Loader_DLL.xex 0x8336E060: set u32@0x0, u32@0x4, u32@0x8, u32@0xc, u32@0x10, u32@0x14 */
void ts4l_set_u32_off0_8336E060(ts4l_word a0)
{
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)2;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)2;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 24) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 36) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 40) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 44) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 48) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 52) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 56) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 60) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 64) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 68) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 72) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 76) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 80) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 84) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 88) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 92) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14464) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14468) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14472) = (ts4l_word)1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14476) = (ts4l_word)1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14480) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14484) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14488) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14492) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14496) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14500) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14504) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14508) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14512) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14516) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14520) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14524) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14528) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14532) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14536) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14540) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14544) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14548) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14552) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14556) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14560) = (ts4l_word)1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14580) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14584) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14588) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14592) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14596) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14600) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14604) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14608) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14612) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14616) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14620) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14624) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14628) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14632) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14636) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14640) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14644) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14648) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14652) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14656) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14660) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 14664) = (ts4l_word)0;
    return;
}

/* Loader_DLL.xex 0x83371D30: if_call_seq u32@0xc, u32@0x3c, u32@0x18, u32@0x40, u32@0x1c, u32@0x1c */
ts4l_word ts4l_if_call_seq_u32_offc_83371D30(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    int t1;
    int t10;
    ts4l_word t12;
    ts4l_word t13;
    ts4l_word t19;

    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a2) + 12);
    if ((int)t1 == 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a2) + 20) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a2) + 56)) + a0);
    } else {
        if ((int)t1 == 1) {
            *(ts4l_word *)((char *)(ts4l_word)(a2) + 24) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a2) + 60)) + a0);
            if ((ts4l_word)a3 != 0) {
                *(ts4l_word *)((char *)(ts4l_word)(a2) + 28) = (ts4l_word)a3;
            } else {
                *(ts4l_word *)((char *)(ts4l_word)(a2) + 28) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a2) + 64)) + a0);
            }
            if ((ts4l_word)a4 != 0) {
                *(ts4l_word *)((char *)(ts4l_word)(a2) + 32) = (ts4l_word)a4;
            } else {
                *(ts4l_word *)((char *)(ts4l_word)(a2) + 32) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a2) + 68)) + a0);
            }
        }
    }
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a2) + 16);
    if ((int)t10 == 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a2) + 36) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a2) + 72)) + a1);
    } else {
        if ((int)t10 == 1 && (int)(*(ts4l_word *)((char *)(ts4l_word)(a2) + 52)) != 1) {
            t12 = *(ts4l_word *)((char *)(ts4l_word)(a2) + 76);
            t13 = *(ts4l_word *)((char *)(ts4l_word)(a2) + 80);
            *(ts4l_word *)((char *)(ts4l_word)(a2) + 40) = (ts4l_word)a1;
            *(ts4l_word *)((char *)(ts4l_word)(a2) + 44) = (ts4l_word)(t12 + a1);
            *(ts4l_word *)((char *)(ts4l_word)(a2) + 48) = (ts4l_word)(t13 + a1);
        }
    }
    t19 = *(ts4l_word *)((char *)(ts4l_word)(a2) + 14560);
    if ((ts4l_word)t19 == 1) {
        fn_8336F3A0((ts4l_word)a2);
    }
    return 0;
}

/* Loader_DLL.xex 0x83390DD0: if_call_seq fn_833E3A30, fn_833E3A30, fn_833E3A30, fn_833E3A30, fn_833E3A30, fn_833E3A30 */
ts4l_word ts4l_if_call_seq_fn_833E3A30_83390DD0(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p7;
    ts4l_word p8;
    ts4l_word p9;
    ts4l_word t10;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((int)a1 == 2) {
        p8 = (ts4l_word)a0;
        p9 = (ts4l_word)768;
    } else {
        if ((int)a1 == 0) {
            fn_833E3A30((ts4l_word)a0, (ts4l_word)0, (ts4l_word)128);
            fn_833E3A30((ts4l_word)(a0 + 128), (ts4l_word)0, (ts4l_word)128);
            fn_833E3A30((ts4l_word)(a0 + 512), (ts4l_word)0, (ts4l_word)64);
            p7 = (ts4l_word)(a0 + 640);
        } else {
            fn_833E3A30((ts4l_word)(a0 + 256), (ts4l_word)0, (ts4l_word)128);
            fn_833E3A30((ts4l_word)(a0 + 384), (ts4l_word)0, (ts4l_word)128);
            fn_833E3A30((ts4l_word)(a0 + 576), (ts4l_word)0, (ts4l_word)64);
            p7 = (ts4l_word)(a0 + 704);
        }
        p8 = (ts4l_word)p7;
        p9 = (ts4l_word)64;
    }
    t10 = fn_833E3A30((ts4l_word)p8, (ts4l_word)0, (ts4l_word)p9);
    return t10;
}

/* Loader_DLL.xex 0x83391C70: get u32@0x3e20, vcall, u32@0x3e20, vcall, u32@0x3e24, vcall */
ts4l_word ts4l_get_u32_off3e20_83391C70(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t8;

    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15904))))((ts4l_word)a1, (ts4l_word)a2, (ts4l_word)(a5 << 1));
    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15904))))((ts4l_word)(a1 + 128), (ts4l_word)(a2 + 8), (ts4l_word)(a5 << 1));
    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15908))))((ts4l_word)(a1 + 512), (ts4l_word)a3, (ts4l_word)(a6 << 1));
    t8 = ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15908))))((ts4l_word)(a1 + 640), (ts4l_word)a4, (ts4l_word)(a6 << 1));
    return t8;
}

/* Loader_DLL.xex 0x83391D08: get u32@0x3e20, vcall, u32@0x3e20, vcall, u32@0x3e24, u32@0xd0 */
ts4l_word ts4l_get_u32_off3e20_83391D08(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t5;
    ts4l_word t8;
    ts4l_word t10;

    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15904))))((ts4l_word)(a1 + 256), (ts4l_word)(a2 + a5), (ts4l_word)(a5 << 1));
    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 15904))))((ts4l_word)(a1 + 384), (ts4l_word)((a2 + a5) + 8), (ts4l_word)(a5 << 1));
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 15908);
    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))(t5))((ts4l_word)(a1 + 576), (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 208)) + a3), (ts4l_word)(a6 << 1));
    t8 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 15908);
    t10 = ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))(t8))((ts4l_word)(a1 + 704), (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 208)) + a4), (ts4l_word)(a6 << 1));
    return t10;
}

/* Loader_DLL.xex 0x83395648: addr fn_833943F8, fn_83393B00, u32@0x3e28, u32@0xc64, fn_83394BE0, fn_83395448 */
void ts4l_addr_fn_833943F8_83395648(ts4l_word a0)
{
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 15912) = (ts4l_word)(ts4l_word)fn_833943F8;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 3172) = (ts4l_word)(ts4l_word)fn_83393B00;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20720) = (ts4l_word)(ts4l_word)fn_83394BE0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20712) = (ts4l_word)(ts4l_word)fn_83395448;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20716) = (ts4l_word)(ts4l_word)fn_83395548;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 15896) = (ts4l_word)(ts4l_word)fn_83393AB0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 15900) = (ts4l_word)(ts4l_word)fn_8349DBB0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 15904) = (ts4l_word)(ts4l_word)fn_8349DA28;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 15908) = (ts4l_word)(ts4l_word)fn_833939C0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 3168) = (ts4l_word)(ts4l_word)fn_833BF110;
    return;
}

/* Loader_DLL.xex 0x83395960: call_seq fn_83354340, lbl_83542CC0, u32@0x0 */
ts4l_word ts4l_call_seq_fn_83354340_83395960(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word t1;
    ts4l_word t2;

    (void)a0;
    t1 = fn_83354340();
    t2 = *(ts4l_word *)((char *)(ts4l_word)((a1 << 2)) + t1);
    *(ts4l_word *)((char *)(ts4l_word)((a1 << 2)) + (ts4l_word)lbl_83542CC0) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)t2;
    return 0;
}

/* Loader_DLL.xex 0x83397940: if_call_seq fn_833C5288, fn_833E1758 */
ts4l_word ts4l_if_call_seq_fn_833C5288_83397940(ts4l_word a0, ts4l_word a1)
{
    fn_833C5288((ts4l_word)a0);
    if ((ts4l_word)(a1 & 0x1) != 0) {
        fn_833E1758((ts4l_word)a0);
    }
    return a0;
}

/* Loader_DLL.xex 0x833979A8: if_get u32@lbl_83542B60, u32@lbl_83542B64, u32@lbl_83542B64, u32@lbl_83542B40, u32@lbl_83542B44, u32@lbl_83542B34 */
void ts4l_if_get_u32_lbl_83542B60_833979A8(void)
{
    int t1;
    int t3;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t4;
    ts4l_word t5;

    t1 = *(ts4l_word *)lbl_83542B60;
    if ((int)t1 == 0) {
        return;
    }
    t3 = *(ts4l_word *)lbl_83542B64;
    if ((int)t3 != 0) {
        t6 = *(ts4l_word *)lbl_83542B48;
        t7 = *(ts4l_word *)lbl_83542B4C;
        *(ts4l_word *)lbl_83542B34 = (ts4l_word)t6;
        *(ts4l_word *)lbl_83542B38 = (ts4l_word)t7;
        return;
    }
    t4 = *(ts4l_word *)lbl_83542B40;
    t5 = *(ts4l_word *)lbl_83542B44;
    *(ts4l_word *)lbl_83542B34 = (ts4l_word)t4;
    *(ts4l_word *)lbl_83542B38 = (ts4l_word)t5;
    return;
}

/* Loader_DLL.xex 0x83398218: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@lbl_83542CE0, u8@0x16 */
void ts4l_if_get_u32_off0_83398218(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p7;
    ts4l_word t1;
    ts4l_word t2;
    unsigned char t4;
    int t6;
    int t9;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)((int)(((int)((t1 & 0x3) + 1) >> 2) + t1) >> 1);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)((int)(((int)((t2 & 0x3) + 1) >> 2) + t2) >> 1);
    t4 = *(unsigned char *)((char *)(ts4l_word)((*(ts4l_word *)lbl_83542CE0)) + 22);
    if ((ts4l_word)(t4 & 0x1) == 0) {
        return;
    }
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    if ((int)(t6 & 0x1) != 0) {
        if ((int)t6 > 0) {
            p7 = (ts4l_word)(t6 + -1);
        } else {
            p7 = (ts4l_word)(t6 + 1);
        }
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)p7;
    }
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    if ((int)(t9 & 0x1) == 0) {
        return;
    }
    if ((int)t9 > 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)(t9 + -1);
        return;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)(t9 + 1);
    return;
}

/* Loader_DLL.xex 0x83398608: call_seq u32@lbl_83542CB0, u32@lbl_83542B8C, u32@lbl_83542C50, fn_833A2D00, u32@lbl_83542B88, u32@lbl_83542CAC */
ts4l_word ts4l_call_seq_u32_lbl_83542CB0_83398608(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t9;
    ts4l_word t10;
    ts4l_word t11;
    ts4l_word t12;

    t1 = *(ts4l_word *)lbl_83542CB0;
    t2 = *(ts4l_word *)lbl_83542B8C;
    fn_833A2D00((ts4l_word)a0, (ts4l_word)t2, (ts4l_word)t2, (ts4l_word)t1, (ts4l_word)(*(ts4l_word *)lbl_83542C50), (ts4l_word)t1, (ts4l_word)2, (ts4l_word)0, (ts4l_word)0);
    t5 = *(ts4l_word *)lbl_83542B88;
    t6 = *(ts4l_word *)lbl_83542CAC;
    fn_833A2D00((ts4l_word)a0, (ts4l_word)t5, (ts4l_word)t5, (ts4l_word)t6, (ts4l_word)(*(ts4l_word *)lbl_83542C4C), (ts4l_word)t6, (ts4l_word)2, (ts4l_word)0, (ts4l_word)0);
    t9 = *(ts4l_word *)lbl_83542CAC;
    t10 = *(ts4l_word *)lbl_83542C4C;
    t11 = *(ts4l_word *)lbl_83542B84;
    t12 = fn_833A2D00((ts4l_word)a0, (ts4l_word)t11, (ts4l_word)t11, (ts4l_word)t9, (ts4l_word)t10, (ts4l_word)t9, (ts4l_word)2, (ts4l_word)0, (ts4l_word)0);
    return t12;
}

/* Loader_DLL.xex 0x83398890: loop_get u16@-0x2, u16@0x0, u16@0x2, u16@-0x4, u16@-0x4, u16@-0x2 */
ts4l_word ts4l_loop_get_u16_0x2_83398890(ts4l_word a0, ts4l_word a1)
{
    ts4l_word c1;
    ts4l_word lv2;
    ts4l_word lv3;
    ts4l_word p8;
    ts4l_word p9;
    unsigned short t4;
    unsigned short t5;
    unsigned short t6;
    unsigned short t7;

    c1 = (ts4l_word)8;
    lv2 = (ts4l_word)1;
    lv3 = (ts4l_word)a0;
    do {
        t4 = *(unsigned short *)((char *)(ts4l_word)(lv3) + -2);
        t5 = *(unsigned short *)((char *)(ts4l_word)(lv3) + 0);
        t6 = *(unsigned short *)((char *)(ts4l_word)(lv3) + 2);
        t7 = *(unsigned short *)((char *)(ts4l_word)(lv3) + -4);
        *(unsigned short *)((char *)(ts4l_word)(lv3) + -4) = (unsigned short)((int)(((((((short)t7) << 3) - ((short)t7)) + ((short)t6)) + lv2) + 3) >> 3);
        *(unsigned short *)((char *)(ts4l_word)(lv3) + -2) = (unsigned short)((int)(((((((((short)t4) << 3) - ((short)t4)) - ((short)t7)) - lv2) + ((short)t5)) + ((short)t6)) + 4) >> 3);
        *(unsigned short *)((char *)(ts4l_word)(lv3) + 0) = (unsigned short)((int)(((((((((short)t5) << 3) - ((short)t5)) - ((short)t6)) + ((short)t4)) + ((short)t7)) + lv2) + 3) >> 3);
        *(unsigned short *)((char *)(ts4l_word)(lv3) + 2) = (unsigned short)((int)(((((((short)t6) << 3) - ((short)t6)) - lv2) + ((short)t7)) + 4) >> 3);
        p8 = (ts4l_word)(lv2 ^ 1);
        p9 = (ts4l_word)((a1 << 1) + lv3);
        lv2 = p8;
        lv3 = p9;
    } while (--c1 != 0);
    return lv3;
}

/* Loader_DLL.xex 0x8339C740: if_set u32@0x0, u32@0x0, u32@0x0, u32@lbl_83542BBC, u32@0x20, u32@0x18 */
ts4l_word ts4l_if_set_u32_off0_8339C740(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, int a4)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t9;
    ts4l_word t10;
    ts4l_word t11;

    (void)a0;
    if ((int)a4 >= 0 && (int)a4 <= 6) {
        t1 = *(ts4l_word *)lbl_83542BBC;
        t2 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 32);
        t3 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 24);
        *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)((((int)t2 * (int)a4) + (t3 << 3)) + (*(ts4l_word *)((char *)(ts4l_word)(t1) + 12)));
        t5 = *(ts4l_word *)lbl_83542BBC;
        t6 = *(ts4l_word *)((char *)(ts4l_word)(t5) + 36);
        t7 = *(ts4l_word *)((char *)(ts4l_word)(t5) + 16);
        *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)((((int)t6 * (int)a4) + ((*(ts4l_word *)((char *)(ts4l_word)(t5) + 28)) << 2)) + t7);
        t9 = *(ts4l_word *)lbl_83542BBC;
        t10 = *(ts4l_word *)((char *)(ts4l_word)(t9) + 36);
        t11 = *(ts4l_word *)((char *)(ts4l_word)(t9) + 20);
        *(ts4l_word *)((char *)(ts4l_word)(a3) + 0) = (ts4l_word)((((int)t10 * (int)a4) + ((*(ts4l_word *)((char *)(ts4l_word)(t9) + 28)) << 2)) + t11);
        return a4;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a3) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)0;
    return a4;
}

/* Loader_DLL.xex 0x8339C7E0: if_call_seq u32@lbl_83542BBC, fn_833C5288, fn_833E1758, u32@lbl_83542BBC, u32@lbl_835437BC, fn_833E1758 */
ts4l_word ts4l_if_call_seq_u32_lbl_83542BBC_8339C7E0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t5;
    ts4l_word t9;
    ts4l_word t13;
    ts4l_word t17;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)lbl_83542BBC;
    if ((ts4l_word)t1 != 0) {
        fn_833C5288((ts4l_word)t1);
        fn_833E1758((ts4l_word)t1);
    }
    *(ts4l_word *)lbl_83542BBC = (ts4l_word)0;
    t5 = *(ts4l_word *)lbl_835437BC;
    if ((ts4l_word)t5 != 0) {
        fn_833E1758((ts4l_word)t5);
        *(ts4l_word *)lbl_835437BC = (ts4l_word)0;
    }
    t9 = *(ts4l_word *)lbl_83542C18;
    if ((ts4l_word)t9 != 0) {
        fn_833E1758((ts4l_word)t9);
        *(ts4l_word *)lbl_83542C18 = (ts4l_word)0;
    }
    t13 = *(ts4l_word *)lbl_83542BF0;
    if ((ts4l_word)t13 != 0) {
        fn_833E1758((ts4l_word)t13);
        *(ts4l_word *)lbl_83542BF0 = (ts4l_word)0;
    }
    t17 = *(ts4l_word *)lbl_83542BE8;
    if ((ts4l_word)t17 != 0) {
        fn_833E1758((ts4l_word)t17);
        *(ts4l_word *)lbl_83542BE8 = (ts4l_word)0;
    }
    return 0;
}

/* Loader_DLL.xex 0x833A24E8: call_seq fn_833DB8A8, fn_833D2440, fn_833D7A08, fn_833D5030, fn_833D4BE0, fn_833D47F0 */
ts4l_word ts4l_call_seq_fn_833DB8A8_833A24E8(ts4l_word a0)
{
    fn_833DB8A8((ts4l_word)a0);
    fn_833D2440((ts4l_word)(a0 + 12));
    fn_833D7A08((ts4l_word)(a0 + 52));
    fn_833D5030((ts4l_word)(a0 + 256));
    fn_833D4BE0((ts4l_word)(a0 + 3380));
    fn_833D47F0((ts4l_word)(a0 + 3392));
    fn_833D42A0((ts4l_word)(a0 + 3404));
    fn_833D3EB0((ts4l_word)(a0 + 3436));
    fn_833D3400((ts4l_word)(a0 + 3448));
    return a0;
}

/* Loader_DLL.xex 0x833A2558: call_seq fn_833D3840, fn_833D4000, fn_833D4408, fn_833D4940, fn_833D4D30, fn_833D54A0 */
ts4l_word ts4l_call_seq_fn_833D3840_833A2558(ts4l_word a0)
{
    ts4l_word t9;

    fn_833D3840((ts4l_word)(a0 + 3448));
    fn_833D4000((ts4l_word)(a0 + 3436));
    fn_833D4408((ts4l_word)(a0 + 3404));
    fn_833D4940((ts4l_word)(a0 + 3392));
    fn_833D4D30((ts4l_word)(a0 + 3380));
    fn_833D54A0((ts4l_word)(a0 + 256));
    fn_833DA808((ts4l_word)(a0 + 52));
    fn_833D28F0((ts4l_word)(a0 + 12));
    t9 = fn_833DBCE0((ts4l_word)a0);
    return t9;
}

/* Loader_DLL.xex 0x833A25C8: call_seq u32@0x8, u32@0xc, u32@0x10, u32@0x14, u32@0x18, fn_83353CF8 */
ts4l_word ts4l_call_seq_u32_off8_833A25C8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t10;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 8);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t6 = fn_83353CF8((ts4l_word)a0);
    fn_833D2460((ts4l_word)(a0 + 12), (ts4l_word)t1, (ts4l_word)t2);
    fn_833D2E70((ts4l_word)(a0 + 12), (ts4l_word)t4, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t6) + 0)));
    t10 = *(ts4l_word *)((char *)(ts4l_word)(t6) + 8);
    fn_833DBDB8((ts4l_word)a0, (ts4l_word)t1, (ts4l_word)t2, (ts4l_word)t3, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t6) + 0)), (ts4l_word)t10, (ts4l_word)t5);
    return 0;
}

/* Loader_DLL.xex 0x833A2648: call_seq fn_83353D00, fn_833A25C8, u32@0x0, u32@0x8, u32@0xc, u32@0x10 */
ts4l_word ts4l_call_seq_fn_83353D00_833A2648(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_83353D00((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)6;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)a1;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_833A25C8;
    t2 = fn_83353D70((ts4l_word)a0);
    return t2;
}

/* Loader_DLL.xex 0x833A28C8: if_call_seq u32@0x8, u32@0xc, u32@0x10, u32@0x14, u32@0x18, u32@0x1c */
ts4l_word ts4l_if_call_seq_u32_off8_833A28C8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    int t5;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t8;
    ts4l_word t9;
    ts4l_word t10;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 8);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 32);
    t8 = fn_83353CF8((ts4l_word)a0);
    t9 = ts4l_get_u32_off47fc_83353CD0((ts4l_word)a0);
    if ((int)t5 == 2) {
        t10 = *(ts4l_word *)((char *)(ts4l_word)(t9) + 8);
        fn_833D55B0((ts4l_word)(a0 + 256), (ts4l_word)t1, (ts4l_word)t2, (ts4l_word)t3, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t8) + 4)), (ts4l_word)t10);
    }
    fn_833D6380((ts4l_word)(a0 + 256), (ts4l_word)t1, (ts4l_word)t2, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t8) + 8)), (ts4l_word)t3, (ts4l_word)t4, (ts4l_word)t5, (ts4l_word)t6, (ts4l_word)t7);
    return 0;
}

/* Loader_DLL.xex 0x833A2960: call_seq fn_83353D00, fn_833A28C8, u32@0x0, u32@0x8, u32@0xc, u32@0x10 */
ts4l_word ts4l_call_seq_fn_83353D00_833A2960(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_83353D00((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)7;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)a1;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 28) = (ts4l_word)a6;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 32) = (ts4l_word)a7;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_833A28C8;
    t2 = fn_83353D70((ts4l_word)a0);
    return t2;
}

/* Loader_DLL.xex 0x833A29D8: call_seq u32@0x8, u32@0xc, u32@0x10, u32@0x14, u32@0x18, u32@0x1c */
ts4l_word ts4l_call_seq_u32_off8_833A29D8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 8);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t7 = fn_83353CF8((ts4l_word)a0);
    fn_833D3930((ts4l_word)(a0 + 3448), (ts4l_word)t1, (ts4l_word)t2, (ts4l_word)t3, (ts4l_word)t4, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t7) + 8)), (ts4l_word)t5, (ts4l_word)t6);
    return 0;
}

/* Loader_DLL.xex 0x833A2A38: call_seq fn_83353D00, fn_833A29D8, u32@0x0, u32@0x8, u32@0xc, u32@0x10 */
ts4l_word ts4l_call_seq_fn_83353D00_833A2A38(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_83353D00((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)a1;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 28) = (ts4l_word)a6;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_833A29D8;
    t2 = fn_83353D70((ts4l_word)a0);
    return t2;
}

/* Loader_DLL.xex 0x833A2AA8: call_seq fn_83353280, fn_833D4DE0 */
ts4l_word ts4l_call_seq_fn_83353280_833A2AA8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t2;

    fn_83353280((ts4l_word)a1, (ts4l_word)((int)a2 * (int)a6));
    t2 = fn_833D4DE0((ts4l_word)(a0 + 3380), (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)a6);
    return t2;
}

/* Loader_DLL.xex 0x833A2B08: call_seq u32@0xc, u32@0x14, u32@0x1c, u32@0x8, u32@0x10, u32@0x18 */
ts4l_word ts4l_call_seq_u32_offc_833A2B08(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 8);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    fn_83353280((ts4l_word)t1, (ts4l_word)((int)t3 * (int)t2));
    fn_833D4DE0((ts4l_word)(a0 + 3380), (ts4l_word)t1, (ts4l_word)t2, (ts4l_word)t4, (ts4l_word)t5, (ts4l_word)t6, (ts4l_word)t3);
    return 0;
}

/* Loader_DLL.xex 0x833A2B70: call_seq fn_83353D00, fn_833A2B08, u32@0x0, u32@0x8, u32@0xc, u32@0x10 */
ts4l_word ts4l_call_seq_fn_83353D00_833A2B70(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_83353D00((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)3;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)a1;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 28) = (ts4l_word)a6;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_833A2B08;
    t2 = fn_83353D70((ts4l_word)a0);
    return t2;
}

/* Loader_DLL.xex 0x833A2BE0: call_seq u32@0x24, u32@0x20, u32@0x1c, u32@0x18, u32@0x14, u32@0x10 */
ts4l_word ts4l_call_seq_u32_off24_833A2BE0(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 36);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 32);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    fn_833D49F0((ts4l_word)(a0 + 3392), (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 8)), (ts4l_word)t7, (ts4l_word)t6, (ts4l_word)t5, (ts4l_word)t4, (ts4l_word)t3, (ts4l_word)t2, (ts4l_word)t1);
    return 0;
}

/* Loader_DLL.xex 0x833A2CB0: call_seq u32@0x24, u32@0x20, u32@0x1c, u32@0x18, u32@0x14, u32@0x10 */
ts4l_word ts4l_call_seq_u32_off24_833A2CB0(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 36);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 32);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    fn_833D40B0((ts4l_word)(a0 + 3436), (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 8)), (ts4l_word)t7, (ts4l_word)t6, (ts4l_word)t5, (ts4l_word)t4, (ts4l_word)t3, (ts4l_word)t2, (ts4l_word)t1);
    return 0;
}

/* Loader_DLL.xex 0x833A3350: call_seq u32@0x8, u32@0x47fc, ts4l_get_u32_off47fc_83353CD0, u32@0xdac, u32@0xc, u32@0x10 */
ts4l_word ts4l_call_seq_u32_off8_833A3350(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 18428) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 8));
    t2 = ts4l_get_u32_off47fc_83353CD0((ts4l_word)a0);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 3500);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(t2) + 12);
    fn_830B0108((ts4l_word)t3, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 16)), (ts4l_word)t4, (ts4l_word)0);
    return 0;
}

/* Loader_DLL.xex 0x833A33A0: call_seq fn_83353D00, u32@0x0, fn_83354318, u32@0x8, fn_833A3350, u32@0x4 */
ts4l_word ts4l_call_seq_fn_83353D00_833A33A0(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;

    t1 = fn_83353D00((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)1;
    t2 = fn_83354318((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_833A3350;
    t3 = fn_83353D70((ts4l_word)a0);
    return t3;
}

/* Loader_DLL.xex 0x833A3400: if_call_seq u32@0x8, u32@0x1c, u32@0x28, u32@0x18, u32@0x30, u32@0x20 */
ts4l_word ts4l_if_call_seq_u32_off8_833A3400(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p12;
    ts4l_word p20;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    int t5;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t10;
    ts4l_word t13;
    ts4l_word t14;
    ts4l_word t15;
    ts4l_word t18;
    ts4l_word t21;
    ts4l_word t22;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 8);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 28);
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 40);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 24);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 48);
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 32);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 12);
    fn_83353280((ts4l_word)t1, (ts4l_word)((int)t3 * (int)t2));
    fn_833D4DE0((ts4l_word)(a0 + 3380), (ts4l_word)t1, (ts4l_word)t3, (ts4l_word)t7, (ts4l_word)t6, (ts4l_word)t4, (ts4l_word)t2);
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 40);
    p12 = (ts4l_word)(((int)t10 * (int)t2) + t1);
    if ((int)t5 != 0) {
        p12 = (ts4l_word)(((((int)t10 * (int)t2) + t1) + 4095) & 0xfffff000);
    }
    t13 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 44);
    t14 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 16);
    t15 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 36);
    fn_83353280((ts4l_word)p12, (ts4l_word)((int)((int)t2 >> 1) * (int)t13));
    fn_833D4DE0((ts4l_word)(a0 + 3380), (ts4l_word)p12, (ts4l_word)t13, (ts4l_word)t14, (ts4l_word)t15, (ts4l_word)((int)t4 >> 1), (ts4l_word)((int)t2 >> 1));
    t18 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 44);
    p20 = (ts4l_word)(((int)((int)t18 * (int)t2) >> 1) + p12);
    if ((int)t5 != 0) {
        p20 = (ts4l_word)(((((int)((int)t18 * (int)t2) >> 1) + p12) + 4095) & 0xfffff000);
    }
    t21 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 36);
    t22 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 20);
    fn_83353280((ts4l_word)p20, (ts4l_word)((int)((int)t2 >> 1) * (int)t18));
    fn_833D4DE0((ts4l_word)(a0 + 3380), (ts4l_word)p20, (ts4l_word)t18, (ts4l_word)t22, (ts4l_word)t21, (ts4l_word)((int)t4 >> 1), (ts4l_word)((int)t2 >> 1));
    return 0;
}

/* Loader_DLL.xex 0x833B73D8: if_call_seq u32@0x0, fn_833B6450, fn_833B5D58 */
ts4l_word ts4l_if_call_seq_u32_off0_833B73D8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4)
{
    ts4l_word t1;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a4) + 0);
    if ((ts4l_word)((t1 >> 8) & 0x7) == 4) {
        return 1;
    }
    if ((ts4l_word)((t1 >> 8) & 0x7) == 0) {
        fn_833B5D58();
        return 0;
    }
    fn_833B6450();
    return 0;
}

/* Loader_DLL.xex 0x833C0540: if_get u32@lbl_83543650, u32@lbl_83543648, u32@lbl_83543640, u32@lbl_83543638, u32@lbl_83543634, u32@lbl_83543630 */
void ts4l_if_get_u32_lbl_83543650_833C0540(int a0)
{
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t8;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;

    if ((int)a0 == 0) {
        t5 = *(ts4l_word *)lbl_83543654;
        t6 = *(ts4l_word *)lbl_8354364C;
        t7 = *(ts4l_word *)lbl_83543644;
        t8 = *(ts4l_word *)lbl_8354363C;
        *(ts4l_word *)lbl_83543634 = (ts4l_word)t5;
        *(ts4l_word *)lbl_83543630 = (ts4l_word)t6;
        *(ts4l_word *)lbl_8354362C = (ts4l_word)t7;
        *(ts4l_word *)lbl_83543628 = (ts4l_word)t8;
        return;
    }
    t1 = *(ts4l_word *)lbl_83543650;
    t2 = *(ts4l_word *)lbl_83543648;
    t3 = *(ts4l_word *)lbl_83543640;
    t4 = *(ts4l_word *)lbl_83543638;
    *(ts4l_word *)lbl_83543634 = (ts4l_word)t1;
    *(ts4l_word *)lbl_83543630 = (ts4l_word)t2;
    *(ts4l_word *)lbl_8354362C = (ts4l_word)t3;
    *(ts4l_word *)lbl_83543628 = (ts4l_word)t4;
    return;
}

/* Loader_DLL.xex 0x833C10E0: call_seq lbl_83543658, u32@lbl_835437C0, fn_833C6580 */
ts4l_word ts4l_call_seq_lbl_83543658_833C10E0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t6;

    t1 = *(ts4l_word *)lbl_835437C0;
    t2 = *(ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 60));
    t3 = *(ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 28));
    t4 = *(ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 4));
    t6 = fn_833C6580((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)0, (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 12))), (ts4l_word)a3, (ts4l_word)1, (ts4l_word)1, (ts4l_word)t4, (ts4l_word)t3, (ts4l_word)t2);
    return t6;
}

/* Loader_DLL.xex 0x833C1160: call_seq lbl_83543658, u32@lbl_835437C0, u32@lbl_83542C94, u32@lbl_83542C98, fn_833C0E30 */
ts4l_word ts4l_call_seq_lbl_83543658_833C1160(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t6;

    t1 = *(volatile ts4l_word *)lbl_835437C0;
    t2 = *(volatile ts4l_word *)lbl_83542C94;
    t3 = *(volatile ts4l_word *)lbl_83542C98;
    t4 = *(volatile ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 76));
    t6 = fn_833C0E30((ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(((int)t1 * 88)) + ((ts4l_word)lbl_83543658 + 72))) + a0), (ts4l_word)(t4 + a1), (ts4l_word)(t4 + a2), (ts4l_word)(t3 + a3), (ts4l_word)(t2 + a4), (ts4l_word)(t2 + a5), (ts4l_word)t3, (ts4l_word)t4);
    return t6;
}

/* Loader_DLL.xex 0x833C2CF0: if_fn  */
ts4l_word ts4l_if_fn_833C2CF0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    ts4l_word p1;
    ts4l_word p2;
    ts4l_word p3;
    ts4l_word p4;
    ts4l_word p5;
    ts4l_word p6;

    p1 = (ts4l_word)a0;
    if ((int)a0 < (int)a1) {
        p1 = (ts4l_word)a1;
    }
    p2 = (ts4l_word)p1;
    if ((int)p1 < (int)a2) {
        p2 = (ts4l_word)a2;
    }
    p3 = (ts4l_word)p2;
    if ((int)p2 < (int)a3) {
        p3 = (ts4l_word)a3;
    }
    p4 = (ts4l_word)p3;
    if ((int)p3 < (int)a4) {
        p4 = (ts4l_word)a4;
    }
    p5 = (ts4l_word)p4;
    if ((int)p4 < (int)a5) {
        p5 = (ts4l_word)a5;
    }
    p6 = (ts4l_word)p5;
    if ((int)p5 < (int)a6) {
        p6 = (ts4l_word)a6;
    }
    if ((int)p6 < (int)a7) {
        return a7;
    }
    return p6;
}

/* Loader_DLL.xex 0x833C2D50: if_fn  */
ts4l_word ts4l_if_fn_833C2D50(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    ts4l_word p1;
    ts4l_word p2;
    ts4l_word p3;
    ts4l_word p4;
    ts4l_word p5;
    ts4l_word p6;

    p1 = (ts4l_word)a0;
    if ((int)a0 > (int)a1) {
        p1 = (ts4l_word)a1;
    }
    p2 = (ts4l_word)p1;
    if ((int)p1 > (int)a2) {
        p2 = (ts4l_word)a2;
    }
    p3 = (ts4l_word)p2;
    if ((int)p2 > (int)a3) {
        p3 = (ts4l_word)a3;
    }
    p4 = (ts4l_word)p3;
    if ((int)p3 > (int)a4) {
        p4 = (ts4l_word)a4;
    }
    p5 = (ts4l_word)p4;
    if ((int)p4 > (int)a5) {
        p5 = (ts4l_word)a5;
    }
    p6 = (ts4l_word)p5;
    if ((int)p5 > (int)a6) {
        p6 = (ts4l_word)a6;
    }
    if ((int)p6 > (int)a7) {
        return a7;
    }
    return p6;
}

/* Loader_DLL.xex 0x833C5218: if_addr fn_833C4650, u32@lbl_835437DC, fn_833C4810, u32@lbl_835437DC, fn_833C42A8, fn_833C4190 */
void ts4l_if_addr_fn_833C4650_833C5218(ts4l_word a0)
{
    *(ts4l_word *)lbl_835437DC = (ts4l_word)(ts4l_word)fn_833C4650;
    if ((int)a0 != 0) {
        *(ts4l_word *)lbl_835437DC = (ts4l_word)(ts4l_word)fn_833C4810;
    }
    *(ts4l_word *)lbl_835437D8 = (ts4l_word)(ts4l_word)fn_833C42A8;
    *(ts4l_word *)lbl_835437D4 = (ts4l_word)(ts4l_word)fn_833C4190;
    *(ts4l_word *)lbl_835437D0 = (ts4l_word)(ts4l_word)fn_833C49D0;
    return;
}

/* Loader_DLL.xex 0x833C5378: call_seq u32@0x20, u32@0xc, fn_83353280, u32@0x24, u32@0x10, fn_83353280 */
ts4l_word ts4l_call_seq_u32_off20_833C5378(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t7;
    ts4l_word t9;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    fn_83353280((ts4l_word)(((int)t1 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 12))), (ts4l_word)t1);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 36);
    fn_83353280((ts4l_word)(((int)t4 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 16))), (ts4l_word)t4);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 36);
    t9 = fn_83353280((ts4l_word)(((int)t7 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 20))), (ts4l_word)t7);
    return t9;
}

/* Loader_DLL.xex 0x833C53E8: call_seq u32@0x20, u32@0xc, fn_83353240, u32@0x24, u32@0x10, fn_83353240 */
ts4l_word ts4l_call_seq_u32_off20_833C53E8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t7;
    ts4l_word t9;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    fn_83353240((ts4l_word)(((int)t1 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 12))), (ts4l_word)t1);
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 36);
    fn_83353240((ts4l_word)(((int)t4 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 16))), (ts4l_word)t4);
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 36);
    t9 = fn_83353240((ts4l_word)(((int)t7 * (int)a1) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 20))), (ts4l_word)t7);
    return t9;
}

/* Loader_DLL.xex 0x833C88D0: call_seq fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8 */
ts4l_word ts4l_call_seq_fn_833DEBD8_833C88D0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t6;

    (void)a0;
    fn_833DEBD8((ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a5);
    fn_833DEBD8((ts4l_word)(a1 + 128), (ts4l_word)(a2 + 8), (ts4l_word)a5);
    fn_833DEBD8((ts4l_word)(a1 + 256), (ts4l_word)((a5 << 3) + a2), (ts4l_word)a5);
    fn_833DEBD8((ts4l_word)(a1 + 384), (ts4l_word)(((a5 << 3) + a2) + 8), (ts4l_word)a5);
    fn_833DEBD8((ts4l_word)(a1 + 512), (ts4l_word)a3, (ts4l_word)a6);
    t6 = fn_833DEBD8((ts4l_word)(a1 + 640), (ts4l_word)a4, (ts4l_word)a6);
    return t6;
}

/* Loader_DLL.xex 0x833C8968: call_seq fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8, fn_833DEBD8 */
ts4l_word ts4l_call_seq_fn_833DEBD8_833C8968(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t6;

    (void)a0;
    fn_833DEBD8((ts4l_word)a1, (ts4l_word)a2, (ts4l_word)(a5 << 1));
    fn_833DEBD8((ts4l_word)(a1 + 128), (ts4l_word)(a2 + 8), (ts4l_word)(a5 << 1));
    fn_833DEBD8((ts4l_word)(a1 + 256), (ts4l_word)(a2 + a5), (ts4l_word)(a5 << 1));
    fn_833DEBD8((ts4l_word)(a1 + 384), (ts4l_word)((a2 + a5) + 8), (ts4l_word)(a5 << 1));
    fn_833DEBD8((ts4l_word)(a1 + 512), (ts4l_word)a3, (ts4l_word)a6);
    t6 = fn_833DEBD8((ts4l_word)(a1 + 640), (ts4l_word)a4, (ts4l_word)a6);
    return t6;
}

/* Loader_DLL.xex 0x833CC848: if_get u32@lbl_83542CE4, u8@0xa, u16@0x0, u16@0x0, u32@lbl_83542CE4, u8@0xb */
void ts4l_if_get_u32_lbl_83542CE4_833CC848(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    unsigned char t2;
    unsigned char t5;
    unsigned char t8;
    unsigned char t11;
    unsigned char t14;
    unsigned char t17;

    (void)a0;
    t2 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 10);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 0) = (unsigned short)(t2 & 0x3);
    if ((ts4l_word)(t2 & 0x3) == 3) {
        *(unsigned short *)((char *)(ts4l_word)(a2) + 0) = (unsigned short)((t2 & 0x3) + 1);
    }
    t5 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 11);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 2) = (unsigned short)(t5 & 0x3);
    if ((ts4l_word)(t5 & 0x3) == 3) {
        *(unsigned short *)((char *)(ts4l_word)(a2) + 2) = (unsigned short)((t5 & 0x3) + 1);
    }
    t8 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 12);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 4) = (unsigned short)(t8 & 0x3);
    if ((ts4l_word)(t8 & 0x3) == 3) {
        *(unsigned short *)((char *)(ts4l_word)(a2) + 4) = (unsigned short)((t8 & 0x3) + 1);
    }
    t11 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 13);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 6) = (unsigned short)(t11 & 0x3);
    if ((ts4l_word)(t11 & 0x3) == 3) {
        *(unsigned short *)((char *)(ts4l_word)(a2) + 6) = (unsigned short)((t11 & 0x3) + 1);
    }
    t14 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 14);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 8) = (unsigned short)(t14 & 0x3);
    if ((ts4l_word)(t14 & 0x3) == 3) {
        *(unsigned short *)((char *)(ts4l_word)(a2) + 8) = (unsigned short)((t14 & 0x3) + 1);
    }
    t17 = *(unsigned char *)((char *)(ts4l_word)(((a1 << 5) + (*(ts4l_word *)lbl_83542CE4))) + 15);
    *(unsigned short *)((char *)(ts4l_word)(a2) + 10) = (unsigned short)(t17 & 0x3);
    if ((ts4l_word)(t17 & 0x3) != 3) {
        return;
    }
    *(unsigned short *)((char *)(ts4l_word)(a2) + 10) = (unsigned short)((t17 & 0x3) + 1);
    return;
}

/* Loader_DLL.xex 0x833D0160: if_call_seq u32@lbl_83542C20, u32@lbl_83542CB0, u32@lbl_83542B8C, u32@lbl_83542C28, u32@lbl_83542C50, fn_833A2D00 */
ts4l_word ts4l_if_call_seq_u32_lbl_83542C20_833D0160(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p7;
    ts4l_word p19;
    int t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t6;
    int t8;
    ts4l_word t9;
    ts4l_word t10;
    ts4l_word t11;
    ts4l_word t14;
    ts4l_word t15;
    ts4l_word t16;
    ts4l_word t17;
    ts4l_word t18;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)lbl_83542C20;
    p7 = (ts4l_word)a0;
    if ((int)t1 != 0) {
        t2 = *(ts4l_word *)lbl_83542CB0;
        t3 = *(ts4l_word *)lbl_83542B8C;
        t4 = *(ts4l_word *)lbl_83542C28;
        t6 = fn_833A2D00((ts4l_word)a1, (ts4l_word)t3, (ts4l_word)t3, (ts4l_word)t2, (ts4l_word)(*(ts4l_word *)lbl_83542C50), (ts4l_word)t2, (ts4l_word)(t4 + 8), (ts4l_word)3, (ts4l_word)1);
        p7 = (ts4l_word)t6;
    }
    t8 = *(ts4l_word *)lbl_83542C1C;
    p19 = (ts4l_word)p7;
    if ((int)t8 != 0) {
        t9 = *(ts4l_word *)lbl_83542B88;
        t10 = *(ts4l_word *)lbl_83542CAC;
        t11 = *(ts4l_word *)lbl_83542C24;
        fn_833A2D00((ts4l_word)a1, (ts4l_word)t9, (ts4l_word)t9, (ts4l_word)t10, (ts4l_word)(*(ts4l_word *)lbl_83542C4C), (ts4l_word)t10, (ts4l_word)(t11 + 8), (ts4l_word)3, (ts4l_word)1);
        t14 = *(ts4l_word *)lbl_83542CAC;
        t15 = *(ts4l_word *)lbl_83542C24;
        t16 = *(ts4l_word *)lbl_83542C4C;
        t17 = *(ts4l_word *)lbl_83542B84;
        t18 = fn_833A2D00((ts4l_word)a1, (ts4l_word)t17, (ts4l_word)t17, (ts4l_word)t14, (ts4l_word)t16, (ts4l_word)t14, (ts4l_word)(t15 + 8), (ts4l_word)3, (ts4l_word)1);
        p19 = (ts4l_word)t18;
    }
    return p19;
}

/* Loader_DLL.xex 0x833D2940: loop_call_seq u32@0x24, lbl_83050DD8, fn_830C1E70, u32@0x0, fn_830C1E70, u32@0x4 */
ts4l_word ts4l_loop_call_seq_u32_off24_833D2940(ts4l_word a0, ts4l_word a1)
{
    ts4l_word lv6;
    ts4l_word lv7;
    ts4l_word p10;
    ts4l_word p11;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t9;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 36) = (ts4l_word)a1;
    t1 = fn_830C1E70((ts4l_word)(ts4l_word)lbl_83050DD8);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)t1;
    t2 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83050DD8 + 1008));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)t2;
    t3 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83050DD8 + 1880));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t3;
    t4 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83050DD8 + 2752));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)t4;
    t5 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83050DD8 + 4272));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)t5;
    lv6 = (ts4l_word)0;
    lv7 = (ts4l_word)a0;
    do {
        t9 = *(ts4l_word *)((char *)(ts4l_word)(lv7) + 0);
        if ((ts4l_word)t9 == 0) {
            return ((2147942400) | 14);
        }
        p10 = (ts4l_word)(lv6 + 1);
        p11 = (ts4l_word)(lv7 + 4);
        lv6 = p10;
        lv7 = p11;
    } while ((int)p10 < 5);
    return 0;
}

/* Loader_DLL.xex 0x833D3890: loop_call_seq u32@0x10, lbl_830522D0, fn_830C1E70, u32@0x0, fn_830C1E70, u32@0x4 */
ts4l_word ts4l_loop_call_seq_u32_off10_833D3890(ts4l_word a0, ts4l_word a1)
{
    ts4l_word lv5;
    ts4l_word lv6;
    ts4l_word p9;
    ts4l_word p10;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t8;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)a1;
    t1 = fn_830C1E70((ts4l_word)(ts4l_word)lbl_830522D0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)t1;
    t2 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_830522D0 + 1632));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)t2;
    t3 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_830522D0 + 2840));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t3;
    t4 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_830522D0 + 4392));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)t4;
    lv5 = (ts4l_word)0;
    lv6 = (ts4l_word)a0;
    do {
        t8 = *(ts4l_word *)((char *)(ts4l_word)(lv6) + 0);
        if ((ts4l_word)t8 == 0) {
            return ((2147942400) | 14);
        }
        p9 = (ts4l_word)(lv5 + 1);
        p10 = (ts4l_word)(lv6 + 4);
        lv5 = p9;
        lv6 = p10;
    } while ((int)p9 < 4);
    return 0;
}

/* Loader_DLL.xex 0x833D54F0: loop_call_seq u32@0xc30, lbl_83056040, fn_830C1E70, u32@0x0, fn_830C1E70, u32@0x4 */
ts4l_word ts4l_loop_call_seq_u32_offc30_833D54F0(ts4l_word a0, ts4l_word a1)
{
    ts4l_word lv8;
    ts4l_word lv9;
    ts4l_word p12;
    ts4l_word p13;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t11;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 3120) = (ts4l_word)a1;
    t1 = fn_830C1E70((ts4l_word)(ts4l_word)lbl_83056040);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)t1;
    t2 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 1760));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)t2;
    t3 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 3768));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t3;
    t4 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 5600));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)t4;
    t5 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 7800));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)t5;
    t6 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 9776));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)t6;
    t7 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_83056040 + 11728));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 24) = (ts4l_word)t7;
    lv8 = (ts4l_word)0;
    lv9 = (ts4l_word)a0;
    do {
        t11 = *(ts4l_word *)((char *)(ts4l_word)(lv9) + 0);
        if ((ts4l_word)t11 == 0) {
            return ((2147942400) | 14);
        }
        p12 = (ts4l_word)(lv8 + 1);
        p13 = (ts4l_word)(lv9 + 4);
        lv8 = p12;
        lv9 = p13;
    } while ((int)p12 < 7);
    return 0;
}

/* Loader_DLL.xex 0x833D6B80: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x0 */
void ts4l_if_get_u32_off0_833D6B80(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t2;
    int t4;
    int t7;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)((int)(((int)((t1 & 0x3) + 1) >> 2) + t1) >> 1);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)((int)(((int)((t2 & 0x3) + 1) >> 2) + t2) >> 1);
    if ((int)(a2 & 0x1) == 0) {
        return;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    if ((int)(t4 & 0x1) != 0) {
        if ((int)t4 > 0) {
            p5 = (ts4l_word)(t4 + -1);
        } else {
            p5 = (ts4l_word)(t4 + 1);
        }
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)p5;
    }
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    if ((int)(t7 & 0x1) == 0) {
        return;
    }
    if ((int)t7 > 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)(t7 + -1);
        return;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)(t7 + 1);
    return;
}

/* Loader_DLL.xex 0x833DBD30: loop_call_seq u32@0x8, lbl_8306EFB0, fn_830C1E70, u32@0x0, fn_830C1E70, u32@0x4 */
ts4l_word ts4l_loop_call_seq_u32_off8_833DBD30(ts4l_word a0, ts4l_word a1)
{
    ts4l_word lv3;
    ts4l_word lv4;
    ts4l_word p7;
    ts4l_word p8;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t6;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)a1;
    t1 = fn_830C1E70((ts4l_word)(ts4l_word)lbl_8306EFB0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)t1;
    t2 = fn_830C1E70((ts4l_word)((ts4l_word)lbl_8306EFB0 + 888));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)t2;
    lv3 = (ts4l_word)0;
    lv4 = (ts4l_word)a0;
    do {
        t6 = *(ts4l_word *)((char *)(ts4l_word)(lv4) + 0);
        if ((ts4l_word)t6 == 0) {
            return ((2147942400) | 14);
        }
        p7 = (ts4l_word)(lv3 + 1);
        p8 = (ts4l_word)(lv4 + 4);
        lv3 = p7;
        lv4 = p8;
    } while ((int)p7 < 2);
    return 0;
}

/* Loader_DLL.xex 0x833E0A10: call_seq lbl_8306F7D0, u32@0x4, u32@0x0, u8@0x8, fn_833E0850 */
ts4l_word ts4l_call_seq_lbl_8306F7D0_833E0A10(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_8306F7D0;
    *(unsigned char *)((char *)(ts4l_word)(a0) + 8) = (unsigned char)0;
    fn_833E0850((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)a6, (ts4l_word)(ts4l_word)lbl_8306F7D0);
    return a0;
}

/* Loader_DLL.xex 0x833E8038: call_seq ts4l_if_call_seq_lbl_8352CA10_833F9160, u32@lbl_83543A14, u32@lbl_83543A14, fn_833F8EC8 */
ts4l_word ts4l_call_seq_fn_833F9160_833E8038(ts4l_word a0)
{
    ts4l_word t2;

    ts4l_if_call_seq_lbl_8352CA10_833F9160((ts4l_word)4);
    t2 = *(ts4l_word *)lbl_83543A14;
    *(ts4l_word *)lbl_83543A14 = (ts4l_word)a0;
    fn_833F8EC8((ts4l_word)4);
    return t2;
}

/* Loader_DLL.xex 0x833E82E8: if_call_seq u32@lbl_8352C230, KeTlsFree, u32@lbl_8352C230, fn_833F8E58 */
ts4l_word ts4l_if_call_seq_u32_lbl_8352C230_833E82E8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p3;
    int t1;
    ts4l_word t2;
    ts4l_word t4;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)lbl_8352C230;
    p3 = (ts4l_word)t1;
    if ((int)t1 != -1) {
        t2 = KeTlsFree((ts4l_word)t1);
        *(ts4l_word *)lbl_8352C230 = (ts4l_word)-1;
        p3 = (ts4l_word)t2;
    }
    t4 = fn_833F8E58((ts4l_word)p3);
    return t4;
}

/* Loader_DLL.xex 0x833F2828: if_tail ts4l_crt_cftoe_833F1F08, fn_833F2000, ts4l_crt_cftog_833F26A0, ts4l_crt_cftof_833F25C8 */
ts4l_word ts4l_if_tail_fn_833F1F08_833F2828(ts4l_word a0, ts4l_word a1, ts4l_word a2, int a3, ts4l_word a4, ts4l_word a5)
{
    if ((int)a3 != 101 && (int)a3 != 69) {
        if ((int)a3 == 102) {
            return ts4l_crt_cftof_833F25C8((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a4, (ts4l_word)0, (ts4l_word)a5);
        }
        if ((int)a3 != 97 && (int)a3 != 65) {
            return ts4l_crt_cftog_833F26A0((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)0);
        }
        return fn_833F2000((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)0);
    }
    return ts4l_crt_cftoe_833F1F08((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)0);
}

/* Loader_DLL.xex 0x833F28A0: if_call_seq fn_833E9E70 */
ts4l_word ts4l_if_call_seq_fn_833E9E70_833F28A0(int a0, int a1, int a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p2;
    ts4l_word p3;
    ts4l_word t1;

    p3 = (ts4l_word)a0;
    if ((int)a0 != 0) {
        p2 = (ts4l_word)a0;
        if ((int)a0 == (int)a1 || (int)a0 == (int)a2) {
            t1 = fn_833E9E70((ts4l_word)a3, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)a6, (ts4l_word)a7);
            p2 = (ts4l_word)t1;
        }
        p3 = (ts4l_word)p2;
    }
    return p3;
}

/* Loader_DLL.xex 0x83401538: if_call_seq u32@lbl_835446D8, u8@0x0, fn_83407480, u32@lbl_835446D8, fn_83400F20 */
ts4l_word ts4l_if_call_seq_u32_lbl_835446D8_83401538(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    unsigned char t2;

    t1 = *(ts4l_word *)lbl_835446D8;
    t2 = *(unsigned char *)((char *)(ts4l_word)(t1) + 0);
    if ((ts4l_word)t2 == 64) {
        *(ts4l_word *)lbl_835446D8 = (ts4l_word)(t1 + 1);
        fn_83400F20((ts4l_word)a0, (ts4l_word)a1);
    } else {
        fn_83407480((ts4l_word)a0);
    }
    return a0;
}

/* Loader_DLL.xex 0x83413D50: if_call_seq u32@lbl_8354BA9C, fn_83410140, u32@lbl_8354BA9C, u32@lbl_8354BA98, fn_83410140, u32@lbl_8354BA98 */
ts4l_word ts4l_if_call_seq_u32_lbl_8354BA9C_83413D50(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t5;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)lbl_8354BA9C;
    if ((ts4l_word)t1 != 0) {
        fn_83410140((ts4l_word)t1);
        *(ts4l_word *)lbl_8354BA9C = (ts4l_word)0;
    }
    t4 = *(ts4l_word *)lbl_8354BA98;
    p6 = (ts4l_word)t4;
    if ((ts4l_word)t4 != 0) {
        t5 = fn_83410140((ts4l_word)t4);
        *(ts4l_word *)lbl_8354BA98 = (ts4l_word)0;
        p6 = (ts4l_word)t5;
    }
    return p6;
}

/* Loader_DLL.xex 0x834141C0: if_get u32@0x0, u32@0x4, RtlNtStatusToDosError, vcall */
ts4l_word ts4l_if_get_u32_off0_834141C0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p4;
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t3;
    ts4l_word t2;
    ts4l_word t6;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    if ((ts4l_word)(t1 & 0xc0000000) == (ts4l_word)(3221225472)) {
        t3 = RtlNtStatusToDosError((ts4l_word)t1);
        p4 = (ts4l_word)t3;
        p5 = (ts4l_word)0;
    } else {
        t2 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 4);
        p4 = (ts4l_word)0;
        p5 = (ts4l_word)t2;
    }
    t6 = ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))(a0))((ts4l_word)p4, (ts4l_word)p5, (ts4l_word)a1);
    return t6;
}

/* Loader_DLL.xex 0x83415B98: call_seq RtlInitAnsiString, u32@0x4, u32@0x0, u32@0x8 */
ts4l_word ts4l_call_seq_RtlInitAnsiString_83415B98(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    RtlInitAnsiString((ts4l_word)a1, (ts4l_word)a2);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)a1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)-4;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)128;
    return a0;
}

/* Loader_DLL.xex 0x83418768: if_call_seq fn_830AB730, u32@0x0, u32@0x0 */
ts4l_word ts4l_if_call_seq_fn_830AB730_83418768(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word loc54[1];
    ts4l_word loc50[1];
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;

    t1 = fn_830AB730((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)(ts4l_word)&loc54[0]);
    if ((ts4l_word)a1 != 0) {
        t2 = loc50[0];
        *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)t2;
    }
    if ((ts4l_word)a2 != 0) {
        t3 = loc54[0];
        *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)t3;
    }
    return t1;
}

/* Loader_DLL.xex 0x83422F20: call_seq fn_83422A60 */
ts4l_word ts4l_call_seq_fn_83422A60_83422F20(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word t1;

    t1 = fn_83422A60((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)-1, (ts4l_word)-1, (ts4l_word)0, (ts4l_word)-1, (ts4l_word)1, (ts4l_word)-1, (ts4l_word)-1, (ts4l_word)0, (ts4l_word)0, (ts4l_word)0, (ts4l_word)a2);
    return t1;
}

/* Loader_DLL.xex 0x83422F70: call_seq fn_83422B28 */
ts4l_word ts4l_call_seq_fn_83422B28_83422F70(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word t1;

    t1 = fn_83422B28((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)-1, (ts4l_word)-1, (ts4l_word)0, (ts4l_word)-1, (ts4l_word)1, (ts4l_word)-1, (ts4l_word)-1, (ts4l_word)0, (ts4l_word)0, (ts4l_word)0, (ts4l_word)a2);
    return t1;
}

/* Loader_DLL.xex 0x83423110: call_seq fn_8342AF50, u32@0xc, u32@0x10, u32@0x1c, u32@0x14, u32@0x18 */
ts4l_word ts4l_call_seq_fn_8342AF50_83423110(ts4l_word a0)
{
    fn_8342AF50((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 24) = (ts4l_word)0;
    return a0;
}

/* Loader_DLL.xex 0x83423678: call_seq fn_834400B0, fn_83423158 */
ts4l_word ts4l_call_seq_fn_834400B0_83423678(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word loc50[2];
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_834400B0((ts4l_word)a0);
    loc50[0] = (ts4l_word)0;
    t2 = fn_83423158((ts4l_word)t1, (ts4l_word)a1, (ts4l_word)a2, (ts4l_word)(ts4l_word)&loc50[0]);
    return t2;
}

/* Loader_DLL.xex 0x83423F10: if_call_seq u32@0x4, u32@0x38, ts4l_if_tail_fn_83413AE8_8340D830, u32@0x8, u32@0x3c, ts4l_if_tail_fn_83413AE8_8340D830 */
ts4l_word ts4l_if_call_seq_u32_off4_83423F10(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p14;
    ts4l_word t1;
    ts4l_word t5;
    ts4l_word t9;
    ts4l_word t12;
    ts4l_word t13;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((ts4l_word)t1 != 0 && (int)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 56)) != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4l_word)t1, (ts4l_word)(612433920));
    }
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
    if ((ts4l_word)t5 != 0 && (int)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 60)) != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4l_word)t5, (ts4l_word)(612433920));
    }
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 76);
    if ((ts4l_word)t9 != 0) {
        fn_83423FA0((ts4l_word)t9, (ts4l_word)1);
    }
    t12 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 80);
    p14 = (ts4l_word)t12;
    if ((ts4l_word)t12 != 0) {
        t13 = fn_83423FA0((ts4l_word)t12, (ts4l_word)1);
        p14 = (ts4l_word)t13;
    }
    return p14;
}

/* Loader_DLL.xex 0x83426388: call_seq u32@0x18, fn_8340D710, u32@0x18, u32@0x0, u32@0x4 */
ts4l_word ts4l_call_seq_u32_off18_83426388(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 24);
    t2 = fn_8340D710((ts4l_word)4096, (ts4l_word)(612433920));
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)4096;
    return t2;
}

/* Loader_DLL.xex 0x8342B0F0: if_call_seq u32@0x4, ts4l_if_tail_fn_83413AE8_8340D830, u32@0x4, u32@0x8, u32@0x0, fn_8340A360 */
ts4l_word ts4l_if_call_seq_u32_off4_8342B0F0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    int t4;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((ts4l_word)t1 != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4l_word)t1, (ts4l_word)(612433920));
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)0;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    if ((int)t4 != -1) {
        fn_8340A360((ts4l_word)t4);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)-1;
    }
    return 0;
}

/* Loader_DLL.xex 0x8342C0D0: if_call_seq u32@0x4, ts4l_if_tail_fn_83413AE8_8340D830, u32@0x0, ts4l_if_tail_fn_83413AE8_8340D830 */
ts4l_word ts4l_if_call_seq_u32_off4_8342C0D0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t5;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((ts4l_word)t1 != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4l_word)t1, (ts4l_word)(612433920));
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    p6 = (ts4l_word)t4;
    if ((ts4l_word)t4 != 0) {
        t5 = ts4l_if_tail_fn_83413AE8_8340D830((ts4l_word)t4, (ts4l_word)(612433920));
        p6 = (ts4l_word)t5;
    }
    return p6;
}

/* Loader_DLL.xex 0x8342F2D8: if_call_seq u32@0x0, fn_830AE238, u32@0x0, ts4l_if_atomic_interlocked_dec_830AF1B8, u32@0x0 */
ts4l_word ts4l_if_call_seq_u32_off0_8342F2D8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t3;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    if ((ts4l_word)t1 != 0) {
        fn_830AE238((ts4l_word)t1);
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        if ((ts4l_word)t3 != 0) {
            ts4l_if_atomic_interlocked_dec_830AF1B8((ts4l_word)t3);
            *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)0;
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x83430318: if_get  */
ts4l_word ts4l_if_get_83430318(ts4l_word a0, ts4l_word a1)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;

    t1 = *(float *)((char *)(ts4l_word)(a0) + 0);
    t2 = *(float *)((char *)(ts4l_word)(a1) + 0);
    if (t1 == t2) {
        t3 = *(float *)((char *)(ts4l_word)(a0) + 4);
        t4 = *(float *)((char *)(ts4l_word)(a1) + 4);
        if (t3 == t4) {
            t5 = *(float *)((char *)(ts4l_word)(a0) + 8);
            t6 = *(float *)((char *)(ts4l_word)(a1) + 8);
            if (t5 == t6) {
                t7 = *(float *)((char *)(ts4l_word)(a0) + 12);
                t8 = *(float *)((char *)(ts4l_word)(a1) + 12);
                if (t7 == t8) {
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Loader_DLL.xex 0x8343FE18: if_get ts4l_png2_png_format_buffer_8343FC58, u32@0x544, vcall */
ts4l_word ts4l_if_get_fn_8343FC58_8343FE18(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p4;
    ts4l_word loc50[20];
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;

    t1 = ts4l_png2_png_format_buffer_8343FC58((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)a1);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 1348);
    p4 = (ts4l_word)t1;
    if ((ts4l_word)t2 != 0) {
        t3 = ((ts4l_word (*)(ts4l_word, ts4l_word))(t2))((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc50[0]);
        p4 = (ts4l_word)t3;
    }
    return p4;
}

/* Loader_DLL.xex 0x83440120: if_call_seq u32@0x0, fn_833E3A30, fn_8344C628, u32@0x0 */
ts4l_word ts4l_if_call_seq_u32_off0_83440120(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p4;
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t3;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    p5 = (ts4l_word)a0;
    if ((ts4l_word)a1 != 0) {
        t1 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
        p4 = (ts4l_word)a0;
        if ((ts4l_word)t1 != 0) {
            fn_833E3A30((ts4l_word)t1, (ts4l_word)0, (ts4l_word)64);
            t3 = fn_8344C628((ts4l_word)t1);
            *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)0;
            p4 = (ts4l_word)t3;
        }
        p5 = (ts4l_word)p4;
    }
    return p5;
}

/* Loader_DLL.xex 0x83440738: loop_get u32@0x14, u32@0x40, u32@0x8c, u32@0x74, u32@0x0, u32@0x14 */
ts4l_word ts4l_loop_get_u32_off14_83440738(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    int t1;
    int t2;
    ts4l_word t13;
    ts4l_word t14;
    ts4l_word t6;
    ts4l_word t25;
    int t34;
    int t41;
    int t45;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    if ((int)t1 == 205 || (int)t1 == 206) {
        t2 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 64);
        if ((int)t2 == 0) {
            t13 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 140);
            t14 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 116);
            if ((ts4l_word)t13 < (ts4l_word)t14) {
                *(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)67;
                ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
            }
            ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 424))) + 4))))((ts4l_word)a0);
            *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)210;
        } else {
            if ((int)t1 == 207) {
                *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)210;
            } else {
                if ((int)t1 != 210) {
                    *(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
                    t6 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0);
                    *(volatile ts4l_word *)((char *)(ts4l_word)(t6) + 24) = (ts4l_word)(*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20));
                    ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
                }
            }
        }
    } else {
        if ((int)t1 == 207) {
            *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)210;
        } else {
            if ((int)t1 != 210) {
                *(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
                t25 = *(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0);
                *(volatile ts4l_word *)((char *)(ts4l_word)(t25) + 24) = (ts4l_word)(*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 20));
                ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
            }
        }
    }
    t34 = *(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 440))) + 20);
    if ((int)t34 == 0) {
        do {
            t41 = ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 440))) + 0))))((ts4l_word)a0);
            if ((int)t41 == 0) {
                return 0;
            }
            t45 = *(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 440))) + 20);
        } while ((int)t45 == 0);
        ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 24))))((ts4l_word)a0);
        fn_8344E298((ts4l_word)a0);
        return 1;
    }
    ((ts4l_word (*)(ts4l_word))((*(volatile ts4l_word *)((char *)(ts4l_word)((*(volatile ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 24))))((ts4l_word)a0);
    fn_8344E298((ts4l_word)a0);
    return 1;
}

/* Loader_DLL.xex 0x83440890: if_get u32@0x14, u32@0x0, u32@0x14, u32@0x0, u32@0x14, u32@0x18 */
ts4l_word ts4l_if_get_u32_off14_83440890(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p16;
    ts4l_word p17;
    int t1;
    ts4l_word t3;
    int t9;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    if ((int)t1 != 200 && (int)t1 != 201) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        *(ts4l_word *)((char *)(ts4l_word)(t3) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t9 = fn_834404D8((ts4l_word)a0);
    if ((int)t9 != 1) {
        p16 = (ts4l_word)t9;
        if ((int)t9 == 2) {
            if ((int)a1 != 0) {
                *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)51;
                ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
            }
            fn_8344E298((ts4l_word)a0);
            p16 = (ts4l_word)2;
        }
        p17 = (ts4l_word)p16;
    } else {
        p17 = (ts4l_word)1;
    }
    return p17;
}

/* Loader_DLL.xex 0x83440958: loop_get u32@0x14, u32@0x1a8, u32@0x0, vcall, u32@0x8c, u32@0x14 */
ts4l_word ts4l_loop_get_u32_off14_83440958(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    int t1;
    int t9;
    int t15;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    if ((int)t1 != 204) {
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 424))) + 0))))((ts4l_word)a0);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 140) = (ts4l_word)0;
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)204;
    }
    t9 = *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 424))) + 8);
    if ((int)t9 != 0) {
        do {
            *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)48;
            ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
            t15 = *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 424))) + 8);
        } while ((int)t15 != 0);
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)((((*(ts4l_word *)((char *)(ts4l_word)(a0) + 68)) == 0) ^ 1) + 205);
    return 1;
}

/* Loader_DLL.xex 0x83440A10: if_get u32@0x14, u32@0x0, u32@0x14, u32@0x0, u32@0x14, u32@0x18 */
ts4l_word ts4l_if_get_u32_off14_83440A10(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word loc50[4];
    int t1;
    ts4l_word t3;
    ts4l_word t9;
    ts4l_word t10;
    ts4l_word t12;
    ts4l_word t13;
    ts4l_word t19;
    ts4l_word t22;
    ts4l_word t23;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    if ((int)t1 != 205) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        *(ts4l_word *)((char *)(ts4l_word)(t3) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 140);
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 116);
    if ((ts4l_word)t9 >= (ts4l_word)t10) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)123;
        ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 4))))((ts4l_word)a0, (ts4l_word)-1);
        return 0;
    }
    t12 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
    if ((ts4l_word)t12 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(t12) + 4) = (ts4l_word)t9;
        t13 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
        *(ts4l_word *)((char *)(ts4l_word)(t13) + 8) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 116));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 8))) + 0))))((ts4l_word)a0);
    }
    t19 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 428);
    loc50[0] = (ts4l_word)0;
    ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t19) + 4))))((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)a2);
    t22 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 140);
    t23 = loc50[0];
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 140) = (ts4l_word)(t23 + t22);
    return t23;
}

/* Loader_DLL.xex 0x83443480: get u32@0x0, u32@0x8, vcall, fn_8344E300, lbl_830751C4, fn_8340F288 */
ts4l_word ts4l_get_u32_off0_83443480(ts4l_word a0)
{
    ts4l_word t5;

    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 8))))((ts4l_word)a0);
    fn_8344E300((ts4l_word)a0);
    t5 = fn_8340F288((ts4l_word)(ts4l_word)lbl_830751C4);
    return t5;
}

/* Loader_DLL.xex 0x83443500: if_get u32@0x0, u32@0x6c, u32@0x68, u32@0x68, u32@0x8, vcall */
ts4l_word ts4l_if_get_u32_off0_83443500(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p7;
    ts4l_word p12;
    ts4l_word t1;
    int t8;
    ts4l_word t11;
    int t4;
    ts4l_word t6;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
    if ((int)a1 < 0) {
        t8 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 108);
        p12 = (ts4l_word)a0;
        if ((int)t8 == 0 || (int)(*(ts4l_word *)((char *)(ts4l_word)(t1) + 104)) >= 3) {
            t11 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t1) + 8))))((ts4l_word)a0);
            p12 = (ts4l_word)t11;
        }
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 108) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t1) + 108)) + 1);
        return p12;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 104);
    p7 = (ts4l_word)a0;
    if ((int)t4 >= (int)a1) {
        t6 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t1) + 8))))((ts4l_word)a0);
        p7 = (ts4l_word)t6;
    }
    return p7;
}

/* Loader_DLL.xex 0x83443860: loop_get u32@0x48, u32@0x80, u32@0x4c, u32@0x80, u32@0x50, u32@0x80 */
void ts4l_loop_get_u32_off48_83443860(ts4l_word a0, ts4l_word a1)
{
    ts4l_word c5;
    ts4l_word lv6;
    ts4l_word p9;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t7;
    ts4l_word t8;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 72);
    if ((ts4l_word)t1 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 128) = (ts4l_word)a1;
    }
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 76);
    if ((ts4l_word)t2 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(t2) + 128) = (ts4l_word)a1;
    }
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 80);
    if ((ts4l_word)t3 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(t3) + 128) = (ts4l_word)a1;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 84);
    if ((ts4l_word)t4 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(t4) + 128) = (ts4l_word)a1;
    }
    c5 = (ts4l_word)4;
    lv6 = (ts4l_word)(a0 + 104);
    do {
        t7 = *(ts4l_word *)((char *)(ts4l_word)(lv6) + -16);
        if ((ts4l_word)t7 != 0) {
            *(ts4l_word *)((char *)(ts4l_word)(t7) + 276) = (ts4l_word)a1;
        }
        t8 = *(ts4l_word *)((char *)(ts4l_word)(lv6) + 0);
        if ((ts4l_word)t8 != 0) {
            *(ts4l_word *)((char *)(ts4l_word)(t8) + 276) = (ts4l_word)a1;
        }
        p9 = (ts4l_word)(lv6 + 4);
        lv6 = p9;
    } while (--c5 != 0);
    return;
}

/* Loader_DLL.xex 0x83443B48: if_get u32@0xe8, u32@0x14, u32@0x0, u32@0x14, u32@0x0, u32@0x14 */
ts4l_word ts4l_if_get_u32_offe8_83443B48(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    int t9;
    ts4l_word t11;
    ts4l_word t4;
    ts4l_word t20;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 232);
    if ((ts4l_word)t1 == 0) {
        t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
        if (((int)t9 != 101 && (int)t9 != 102) && (int)t9 != 103) {
            *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
            t11 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
            *(ts4l_word *)((char *)(ts4l_word)(t11) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
            ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        }
    } else {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
        t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        *(ts4l_word *)((char *)(ts4l_word)(t4) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t20 = ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 356))) + 20))))((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)a2);
    return t20;
}

/* Loader_DLL.xex 0x83443BE8: if_get u32@0x14, u32@0x0, u32@0x14, u32@0x0, u32@0x14, u32@0x18 */
ts4l_word ts4l_if_get_u32_off14_83443BE8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    int t1;
    ts4l_word t3;
    ts4l_word t21;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    if ((int)t1 != 100) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        *(ts4l_word *)((char *)(ts4l_word)(t3) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 16))))((ts4l_word)a0);
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 8))))((ts4l_word)a0);
    fn_83450460((ts4l_word)a0);
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 356))) + 16))))((ts4l_word)a0);
    t21 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 16))))((ts4l_word)a0);
    return t21;
}

/* Loader_DLL.xex 0x834441F8: call_seq lbl_830752E0, fn_83443FF8, lbl_830751E0, fn_83443FF8 */
ts4l_word ts4l_call_seq_lbl_830752E0_834441F8(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word t2;

    fn_83443FF8((ts4l_word)a0, (ts4l_word)0, (ts4l_word)(ts4l_word)lbl_830752E0, (ts4l_word)a1, (ts4l_word)a2);
    t2 = fn_83443FF8((ts4l_word)a0, (ts4l_word)1, (ts4l_word)(ts4l_word)lbl_830751E0, (ts4l_word)a1, (ts4l_word)a2);
    return t2;
}

/* Loader_DLL.xex 0x8344CD88: get ts4l_jpeg_per_scan_setup_8344CAC0, ts4l_jpeg_latch_quant_tables_8344CCB0, u32@0x1c0, u32@0x0, vcall, u32@0x1b0 */
ts4l_word ts4l_get_fn_8344CAC0_8344CD88(ts4l_word a0)
{
    ts4l_word t8;
    ts4l_word t9;
    ts4l_word t10;

    ts4l_jpeg_per_scan_setup_8344CAC0();
    ts4l_jpeg_latch_quant_tables_8344CCB0((ts4l_word)a0);
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 448))) + 0))))((ts4l_word)a0);
    t8 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 432))) + 0))))((ts4l_word)a0);
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 432);
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 440);
    *(ts4l_word *)((char *)(ts4l_word)(t10) + 0) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t9) + 4));
    return t8;
}

/* Loader_DLL.xex 0x8344CF28: get u32@0x1b8, ts4l_jpeg_consume_markers_8344CDF8, u32@0x0, u32@0x10, u32@0x14, u32@0x18 */
ts4l_word ts4l_get_u32_off1b8_8344CF28(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t7;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 440);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)(ts4l_word)ts4l_jpeg_consume_markers_8344CDF8;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)1;
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 16))))((ts4l_word)a0);
    t7 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 444))) + 0))))((ts4l_word)a0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 164) = (ts4l_word)0;
    return t7;
}

/* Loader_DLL.xex 0x8344D248: if_get u32@0x4, u32@0x0, u32@0x14, u32@0x0, u32@0x18, u32@0x0 */
ts4l_word ts4l_if_get_u32_off4_8344D248(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p9;
    ts4l_word t1;
    ts4l_word t16;
    ts4l_word t24;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((ts4l_word)a2 > (ts4l_word)((999948288) | 51696)) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)54;
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 24) = (ts4l_word)3;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    p9 = (ts4l_word)a2;
    if ((ts4l_word)(a2 & 0x7) != 0) {
        p9 = (ts4l_word)((a2 - (a2 & 0x7)) + 8);
    }
    if ((int)a1 < 0 || (int)a1 >= 2) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)14;
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 24) = (ts4l_word)a1;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t16 = fn_83456278((ts4l_word)a0, (ts4l_word)(p9 + 16));
    if ((ts4l_word)t16 == 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)54;
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 24) = (ts4l_word)4;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 76) = (ts4l_word)((p9 + (*(ts4l_word *)((char *)(ts4l_word)(t1) + 76))) + 16);
    t24 = *(ts4l_word *)((char *)(ts4l_word)(((a1 + 15) << 2)) + t1);
    *(ts4l_word *)((char *)(ts4l_word)(t16) + 4) = (ts4l_word)p9;
    *(ts4l_word *)((char *)(ts4l_word)(t16) + 8) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t16) + 0) = (ts4l_word)t24;
    *(ts4l_word *)((char *)(ts4l_word)(((a1 + 15) << 2)) + t1) = (ts4l_word)t16;
    return (t16 + 16);
}

/* Loader_DLL.xex 0x8344D530: if_get u32@0x4, u32@0x0, u32@0x14, u32@0x0, u32@0x18, u32@0x0 */
ts4l_word ts4l_if_get_u32_off4_8344D530(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t8;

    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((int)a1 != 1) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)14;
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 24) = (ts4l_word)a1;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t8 = fn_8344D070((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)584);
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 4) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 8) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 12) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 32) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 40) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 44) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t1) + 68));
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 68) = (ts4l_word)t8;
    return t8;
}

/* Loader_DLL.xex 0x8344D5C8: if_get u32@0x4, u32@0x0, u32@0x14, u32@0x0, u32@0x18, u32@0x0 */
ts4l_word ts4l_if_get_u32_off4_8344D5C8(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t8;

    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    if ((int)a1 != 1) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)14;
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 24) = (ts4l_word)a1;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t8 = fn_8344D070((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)584);
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 4) = (ts4l_word)a4;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 8) = (ts4l_word)a3;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 12) = (ts4l_word)a5;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 32) = (ts4l_word)a2;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 40) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t8) + 44) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t1) + 72));
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 72) = (ts4l_word)t8;
    return t8;
}

/* Loader_DLL.xex 0x8344ED48: if_get u32@0x54, u32@0x1a8, u32@0x1d0, u32@0x8, vcall, u32@0xc */
ts4l_word ts4l_if_get_u32_off54_8344ED48(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p6;
    int t1;
    ts4l_word t2;
    ts4l_word t5;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 84);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 424);
    p6 = (ts4l_word)a0;
    if ((int)t1 != 0) {
        t5 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 464))) + 8))))((ts4l_word)a0);
        p6 = (ts4l_word)t5;
    }
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 12) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t2) + 12)) + 1);
    return p6;
}

/* Loader_DLL.xex 0x8344ED98: if_get u32@0x14, u32@0x1a8, u32@0x0, u32@0x14, u32@0x0, u32@0x14 */
ts4l_word ts4l_if_get_u32_off14_8344ED98(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p20;
    int t1;
    ts4l_word t2;
    ts4l_word t4;
    int t10;
    ts4l_word t17;
    ts4l_word t19;
    ts4l_word t16;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 424);
    if ((int)t1 != 207) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)20;
        t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 0);
        *(ts4l_word *)((char *)(ts4l_word)(t4) + 24) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 20));
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 84);
    if (((int)t10 != 0 && (int)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 104)) != 0) && (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 136)) != 0) {
        t17 = *(ts4l_word *)((char *)(ts4l_word)(t2) + 24);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 464) = (ts4l_word)t17;
        t19 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t17) + 12))))((ts4l_word)a0);
        *(ts4l_word *)((char *)(ts4l_word)(t2) + 8) = (ts4l_word)0;
        p20 = (ts4l_word)t19;
    } else {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)46;
        t16 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        p20 = (ts4l_word)t16;
    }
    return p20;
}

/* Loader_DLL.xex 0x8344F038: call_seq fn_8344EFB0, fn_8344EFB0 */
ts4l_word ts4l_call_seq_fn_8344EFB0_8344F038(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8344EFB0((ts4l_word)a0, (ts4l_word)255);
    t2 = fn_8344EFB0((ts4l_word)a0, (ts4l_word)a1);
    return t2;
}

/* Loader_DLL.xex 0x8344F080: call_seq fn_8344EFB0, fn_8344EFB0 */
ts4l_word ts4l_call_seq_fn_8344EFB0_8344F080(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8344EFB0((ts4l_word)a0, (ts4l_word)(((int)a1 >> 8) & 0xff));
    t2 = fn_8344EFB0((ts4l_word)a0, (ts4l_word)(a1 & 0xff));
    return t2;
}

/* Loader_DLL.xex 0x8344F780: call_seq fn_8344EFB0, fn_8344EFB0, fn_8344EFB0, fn_8344EFB0, u32@0xc8, fn_8344EFB0 */
ts4l_word ts4l_call_seq_fn_8344EFB0_8344F780(ts4l_word a0)
{
    ts4l_word t5;
    ts4l_word t7;

    fn_8344EFB0((ts4l_word)a0, (ts4l_word)255);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)221);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)0);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)4);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 200);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)(((int)t5 >> 8) & 0xff));
    t7 = fn_8344EFB0((ts4l_word)a0, (ts4l_word)(t5 & 0xff));
    return t7;
}

/* Loader_DLL.xex 0x8344FF38: if_get u32@0x0, u32@0x14, u32@0x0, u32@0x0, vcall, fn_8344EFB0 */
ts4l_word ts4l_if_get_u32_off0_8344FF38(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t9;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((ts4l_word)a2 > 65533) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)11;
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
    }
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)255);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)a1);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)(((int)(a2 + 2) >> 8) & 0xff));
    t9 = fn_8344EFB0((ts4l_word)a0, (ts4l_word)((a2 + 2) & 0xff));
    return t9;
}

/* Loader_DLL.xex 0x8344FFC0: if_call_seq u32@0x164, fn_8344EFB0, fn_8344EFB0, u32@0x1c, u32@0xd0, fn_8344FD18 */
ts4l_word ts4l_if_call_seq_u32_off164_8344FFC0(ts4l_word a0)
{
    ts4l_word p6;
    ts4l_word p9;
    ts4l_word t1;
    ts4l_word t3;
    int t4;
    ts4l_word t5;
    int t7;
    ts4l_word t8;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 356);
    fn_8344EFB0((ts4l_word)a0, (ts4l_word)255);
    t3 = fn_8344EFB0((ts4l_word)a0, (ts4l_word)216);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 28) = (ts4l_word)0;
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 208);
    p6 = (ts4l_word)t3;
    if ((int)t4 != 0) {
        t5 = fn_8344FD18((ts4l_word)a0);
        p6 = (ts4l_word)t5;
    }
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 220);
    p9 = (ts4l_word)p6;
    if ((int)t7 != 0) {
        t8 = fn_8344FE30((ts4l_word)a0);
        p9 = (ts4l_word)t8;
    }
    return p9;
}

/* Loader_DLL.xex 0x83450710: call_seq u32@0x600, fn_83445FC0 */
ts4l_word ts4l_call_seq_u32_off600_83450710(ts4l_word a0)
{
    ts4l_word loc50[2];
    ts4l_word t1;
    ts4l_word t2;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 1536);
    *(unsigned char *)((char *)loc50 + 0) = (unsigned char)((t1) >> 24);
    *(unsigned char *)((char *)loc50 + 1) = (unsigned char)((t1 >> 16) & 0xff);
    *(unsigned char *)((char *)loc50 + 2) = (unsigned char)((t1 >> 8) & 0xff);
    *(unsigned char *)((char *)loc50 + 3) = (unsigned char)t1;
    t2 = fn_83445FC0((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)4);
    return t2;
}

/* Loader_DLL.xex 0x83456438: if_set fn_8346BD78, u32@0xc, u32@0x0, lbl_83086AC0, u32@0x14, u32@0x0 */
ts4l_word ts4l_if_set_fn_8346BD78_83456438(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p8;
    ts4l_word t1;
    ts4l_word t7;

    t1 = fn_8346BD78();
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 12) = (ts4l_word)t1;
    p8 = (ts4l_word)t1;
    if ((ts4l_word)t1 == 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)63;
        fn_833E3028((ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0)) + 24), (ts4l_word)(ts4l_word)lbl_83086AC0, (ts4l_word)80);
        t7 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        p8 = (ts4l_word)t7;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)(ts4l_word)fn_83456300;
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 4) = (ts4l_word)(ts4l_word)fn_83456398;
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 8) = (ts4l_word)(ts4l_word)fn_83456430;
    return p8;
}

/* Loader_DLL.xex 0x83456B38: if_get u32@0x1ac, u32@0x1c8, u32@0x8, u32@0x1c8, u32@0x8, fn_834568E8 */
ts4l_word ts4l_if_get_u32_off1ac_83456B38(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p7;
    ts4l_word p12;
    ts4l_word t1;
    ts4l_word t11;
    int t5;
    ts4l_word t6;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 428);
    if ((int)a1 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)4;
        t11 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        p12 = (ts4l_word)t11;
    } else {
        t5 = *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 456))) + 8);
        if ((int)t5 != 0) {
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_83456990;
            t6 = fn_834565E0();
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 64) = (ts4l_word)0;
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 68) = (ts4l_word)0;
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 76) = (ts4l_word)0;
            p7 = (ts4l_word)t6;
        } else {
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_834568E8;
            p7 = (ts4l_word)a0;
        }
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 48) = (ts4l_word)0;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 52) = (ts4l_word)0;
        p12 = (ts4l_word)p7;
    }
    return p12;
}

/* Loader_DLL.xex 0x8345A0F8: if_get u32@0x1b4, u32@0x54, u32@0x54, u32@0x1c8, u32@0x4, u32@0x4 */
ts4l_word ts4l_if_get_u32_off1b4_8345A0F8(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p12;
    ts4l_word p13;
    ts4l_word p18;
    ts4l_word t1;
    ts4l_word t17;
    int t3;
    ts4l_word t6;
    ts4l_word t7;
    ts4l_word t8;
    ts4l_word t9;
    ts4l_word t11;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 436);
    if ((int)a1 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)4;
        t17 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        p18 = (ts4l_word)t17;
    } else {
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 84);
        if ((int)t3 != 0) {
            t6 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 12);
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(ts4l_word)fn_8345A060;
            p12 = (ts4l_word)a0;
            if ((ts4l_word)t6 == 0) {
                t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
                t8 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 16);
                t9 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 8);
                t11 = ((ts4l_word (*)(ts4l_word, ts4l_word, ts4l_word, ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t7) + 28))))((ts4l_word)a0, (ts4l_word)t9, (ts4l_word)0, (ts4l_word)t8, (ts4l_word)1);
                *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)t11;
                p12 = (ts4l_word)t11;
            }
            p13 = (ts4l_word)p12;
        } else {
            *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 456))) + 4));
            p13 = (ts4l_word)a0;
        }
        p18 = (ts4l_word)p13;
    }
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 24) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)0;
    return p18;
}

/* Loader_DLL.xex 0x8345CE78: if_get u32@0x20, u32@0x18, u32@0xc, vcall, u32@0x0, u32@0x0 */
ts4l_word ts4l_if_get_u32_off20_8345CE78(ts4l_word a0)
{
    ts4l_word p7;
    ts4l_word t1;
    ts4l_word t2;
    int t4;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 24);
    t4 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t2) + 12))))((ts4l_word)t1);
    p7 = (ts4l_word)t4;
    if ((int)t4 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 0));
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 4));
        p7 = (ts4l_word)1;
    }
    return p7;
}

/* Loader_DLL.xex 0x8345D030: if_call_seq ts4l_ex8_emit_bits_8345CED8, u32@0x8, u32@0xc */
ts4l_word ts4l_if_call_seq_fn_8345CED8_8345D030(ts4l_word a0)
{
    int t1;

    t1 = ts4l_ex8_emit_bits_8345CED8((ts4l_word)a0, (ts4l_word)127, (ts4l_word)7);
    if ((int)t1 == 0) {
        return t1;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)0;
    return 1;
}

/* Loader_DLL.xex 0x8345E388: if_get u32@0x20, u32@0x18, u32@0xc, vcall, u32@0x20, u32@0x0 */
ts4l_word ts4l_if_get_u32_off20_8345E388(ts4l_word a0)
{
    ts4l_word p11;
    ts4l_word t1;
    ts4l_word t2;
    int t4;
    ts4l_word t7;
    ts4l_word t10;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(t1) + 24);
    t4 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t2) + 12))))((ts4l_word)t1);
    p11 = (ts4l_word)t4;
    if ((int)t4 == 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 32))) + 0))) + 20) = (ts4l_word)24;
        t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
        t10 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t7) + 0))) + 0))))((ts4l_word)t7);
        p11 = (ts4l_word)t10;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 16) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 0));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 4));
    return p11;
}

/* Loader_DLL.xex 0x8345F1F0: call_seq u32@0x18, u32@0x174, u32@0x0, u32@0x10, u32@0x18, u32@0x4 */
ts4l_word ts4l_call_seq_u32_off18_8345F1F0(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t7;
    ts4l_word t8;
    ts4l_word t10;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 24);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 372);
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 16) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t1) + 0));
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 20) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 4));
    ts4l_ex8_emit_eobrun_8345E788((ts4l_word)t2);
    t7 = ts4l_ex8_emit_bits_8345E408((ts4l_word)t2, (ts4l_word)127, (ts4l_word)7);
    t8 = *(ts4l_word *)((char *)(ts4l_word)(t2) + 16);
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 24) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 28) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 24))) + 0) = (ts4l_word)t8;
    t10 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 24);
    *(ts4l_word *)((char *)(ts4l_word)(t10) + 4) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t2) + 20));
    return t7;
}

/* Loader_DLL.xex 0x83460A30: if_get u32@0x15c, u32@0x0, u32@0x14, u32@0x0, u32@0x0, vcall */
ts4l_word ts4l_if_get_u32_off15c_83460A30(ts4l_word a0, int a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t5;
    ts4l_word t7;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 348);
    p6 = (ts4l_word)a0;
    if ((int)a1 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 20) = (ts4l_word)4;
        t5 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 0))))((ts4l_word)a0);
        p6 = (ts4l_word)t5;
    }
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 52) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 56) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 48) = (ts4l_word)t7;
    *(ts4l_word *)((char *)(ts4l_word)(t1) + 60) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 244)) << 1);
    return p6;
}

/* Loader_DLL.xex 0x834635E8: get u32@0x154, u32@0xc, u32@0x164, u32@0x4, vcall, u32@0x164 */
ts4l_word ts4l_get_u32_off154_834635E8(ts4l_word a0)
{
    ts4l_word t7;

    *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 340))) + 12) = (ts4l_word)0;
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 356))) + 4))))((ts4l_word)a0);
    t7 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 356))) + 8))))((ts4l_word)a0);
    return t7;
}

/* Loader_DLL.xex 0x83463640: if_get u32@0x174, u32@0x154, u32@0x8, vcall, u32@0x14, u32@0x14 */
ts4l_word ts4l_if_get_u32_off174_83463640(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t4;
    ts4l_word t5;
    int t10;
    int t6;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 372);
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 340);
    t4 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(t1) + 8))))((ts4l_word)a0);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(t2) + 20);
    if ((ts4l_word)t5 >= 1) {
        if ((ts4l_word)t5 != 1) {
            if ((ts4l_word)t5 < 3) {
                t10 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 184);
                if ((int)t10 != 0) {
                    *(ts4l_word *)((char *)(ts4l_word)(t2) + 20) = (ts4l_word)1;
                }
                *(ts4l_word *)((char *)(ts4l_word)(t2) + 32) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t2) + 32)) + 1);
            }
        } else {
            *(ts4l_word *)((char *)(ts4l_word)(t2) + 20) = (ts4l_word)2;
        }
    } else {
        *(ts4l_word *)((char *)(ts4l_word)(t2) + 20) = (ts4l_word)2;
        t6 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 184);
        if ((int)t6 == 0) {
            *(ts4l_word *)((char *)(ts4l_word)(t2) + 32) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t2) + 32)) + 1);
        }
    }
    *(ts4l_word *)((char *)(ts4l_word)(t2) + 24) = (ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t2) + 24)) + 1);
    return t4;
}

/* Loader_DLL.xex 0x83463978: loop_set u16@0x0, u16@0x0, u16@0x0, u32@0x16a4, u32@0x16a0, u16@0x48c */
void ts4l_loop_set_u16_off0_83463978(ts4l_word a0)
{
    ts4l_word c1;
    ts4l_word lv2;
    ts4l_word p3;
    ts4l_word c4;
    ts4l_word lv5;
    ts4l_word p6;
    ts4l_word c7;
    ts4l_word lv8;
    ts4l_word p9;

    c1 = (ts4l_word)286;
    lv2 = (ts4l_word)(a0 + 136);
    do {
        *(unsigned short *)((char *)(ts4l_word)((lv2 + 4)) + 0) = (unsigned short)0;
        p3 = (ts4l_word)(lv2 + 4);
        lv2 = p3;
    } while (--c1 != 0);
    c4 = (ts4l_word)30;
    lv5 = (ts4l_word)(a0 + 2428);
    do {
        *(unsigned short *)((char *)(ts4l_word)((lv5 + 4)) + 0) = (unsigned short)0;
        p6 = (ts4l_word)(lv5 + 4);
        lv5 = p6;
    } while (--c4 != 0);
    c7 = (ts4l_word)19;
    lv8 = (ts4l_word)(a0 + 2672);
    do {
        *(unsigned short *)((char *)(ts4l_word)((lv8 + 4)) + 0) = (unsigned short)0;
        p9 = (ts4l_word)(lv8 + 4);
        lv8 = p9;
    } while (--c7 != 0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 5796) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 5792) = (ts4l_word)0;
    *(unsigned short *)((char *)(ts4l_word)(a0) + 1164) = (unsigned short)1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 5800) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 5784) = (ts4l_word)0;
    return;
}

/* Loader_DLL.xex 0x8346E0B8: call_seq fn_8346DB30, fn_8346DE20 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346E0B8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    t2 = fn_8346DE20((ts4l_word)a0, (ts4l_word)a1);
    return t2;
}

/* Loader_DLL.xex 0x8346E2C0: call_seq fn_8346DB30, fn_8346DE20, fn_8346E100 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346E2C0(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t3;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    fn_8346DE20((ts4l_word)a0, (ts4l_word)a1);
    t3 = fn_8346E100((ts4l_word)a1);
    return t3;
}

/* Loader_DLL.xex 0x8346E310: call_seq fn_8346DB30, fn_8346DE20 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346E310(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    t2 = fn_8346DE20((ts4l_word)a0, (ts4l_word)a1);
    return t2;
}

/* Loader_DLL.xex 0x8346F428: call_seq fn_8346DB30, fn_8346F260 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346F428(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    t2 = fn_8346F260((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)3);
    return t2;
}

/* Loader_DLL.xex 0x8346F478: call_seq fn_8346DB30, fn_8346F260, fn_8346E100 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346F478(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t3;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    fn_8346F260((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)3);
    t3 = fn_8346E100((ts4l_word)a1);
    return t3;
}

/* Loader_DLL.xex 0x8346F4D0: call_seq fn_8346DB30, fn_8346F260 */
ts4l_word ts4l_call_seq_fn_8346DB30_8346F4D0(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t2;

    fn_8346DB30((ts4l_word)(a0 + 8), (ts4l_word)a1);
    t2 = fn_8346F260((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)3);
    return t2;
}

/* Loader_DLL.xex 0x83471518: call_seq fn_83471298 */
ts4l_word ts4l_call_seq_fn_83471298_83471518(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;

    t1 = fn_83471298((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)((int)a1 * (int)a5), (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)((int)a3 * (int)a5), (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)1, (ts4l_word)a6, (ts4l_word)1);
    return t1;
}

/* Loader_DLL.xex 0x83477570: if_get  */
ts4l_word ts4l_if_get_83477570(ts4l_word a0, ts4l_word a1)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;

    t1 = *(float *)((char *)(ts4l_word)(a0) + 0);
    t2 = *(float *)((char *)(ts4l_word)(a1) + 0);
    if (t1 == t2) {
        t3 = *(float *)((char *)(ts4l_word)(a0) + 4);
        t4 = *(float *)((char *)(ts4l_word)(a1) + 4);
        if (t3 == t4) {
            t5 = *(float *)((char *)(ts4l_word)(a0) + 8);
            t6 = *(float *)((char *)(ts4l_word)(a1) + 8);
            if (t5 == t6) {
                t7 = *(float *)((char *)(ts4l_word)(a0) + 12);
                t8 = *(float *)((char *)(ts4l_word)(a1) + 12);
                if (t7 == t8) {
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Loader_DLL.xex 0x83488E48: if_get u32@0x20, lbl_83085E4C, u32@0x0, u32@0x0, u32@0x0, vcall */
ts4l_word ts4l_if_get_u32_off20_83488E48(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;
    ts4l_word t10;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E4C;
    if ((ts4l_word)t1 != 0) {
        ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t1) + 0))) + 0))))((ts4l_word)t1, (ts4l_word)1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    }
    fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 40)));
    t10 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 36)));
    _InterlockedDecrement((volatile long *)(ts4l_word)((ts4l_word)lbl_83544F18));
    return t10;
}

/* Loader_DLL.xex 0x83488F98: call_seq u32@0x14, lbl_83085E40, u32@0x0, fn_8340A360, u32@0x8, fn_8340A360 */
ts4l_word ts4l_call_seq_u32_off14_83488F98(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t4;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    fn_8340A360((ts4l_word)t1);
    t4 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)));
    return t4;
}

/* Loader_DLL.xex 0x83488FE0: call_seq lbl_83085E40, u8@0x10, u32@0x0, u32@0x4, fn_8340D1C8, u32@0x8 */
ts4l_word ts4l_call_seq_lbl_83085E40_83488FE0(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;

    *(unsigned char *)((char *)(ts4l_word)(a0) + 16) = (unsigned char)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    t1 = fn_8340D1C8((ts4l_word)0, (ts4l_word)0, (ts4l_word)0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)0;
    t2 = fn_8340CEF0((ts4l_word)0, (ts4l_word)0, (ts4l_word)0, (ts4l_word)0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)t2;
    return a0;
}

/* Loader_DLL.xex 0x834890B0: if_call_seq u32@0x1c, fn_8340D0A0, u32@0x1c, u32@0x20, u32@0x2c, u32@0x28 */
ts4l_word ts4l_if_call_seq_u32_off1c_834890B0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p3;
    ts4l_word t1;
    ts4l_word t2;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    p3 = (ts4l_word)t1;
    if ((ts4l_word)t1 != 0) {
        t2 = fn_8340D0A0((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
        p3 = (ts4l_word)t2;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 44) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 40) = (ts4l_word)-1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 48) = (ts4l_word)-1;
    return p3;
}

/* Loader_DLL.xex 0x83489110: if_call_seq u32@0x1c, lbl_83085E78, u32@0x0, fn_8340D0A0, u32@0x1c, u32@0x20 */
ts4l_word ts4l_if_call_seq_u32_off1c_83489110(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t7;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E78;
    if ((ts4l_word)t1 != 0) {
        fn_8340D0A0((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 44) = (ts4l_word)0;
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 40) = (ts4l_word)-1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 48) = (ts4l_word)-1;
    fn_8340A360((ts4l_word)t4);
    t7 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)));
    return t7;
}

/* Loader_DLL.xex 0x83489240: if_get u32@0x44, fn_83488ED8, u32@0x44, u32@0x0, u32@0x4, vcall */
ts4l_word ts4l_if_get_u32_off44_83489240(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p23;
    ts4l_word p24;
    ts4l_word t1;
    ts4l_word t3;
    ts4l_word t9;
    ts4l_word t11;
    ts4l_word t17;
    ts4l_word t19;
    ts4l_word t22;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 68);
    if ((ts4l_word)t1 != 0) {
        fn_83488ED8((ts4l_word)t1);
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 68);
        if ((ts4l_word)t3 != 0) {
            ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t3) + 0))) + 4))))((ts4l_word)t3, (ts4l_word)1);
        }
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 68) = (ts4l_word)0;
    }
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 72);
    if ((ts4l_word)t9 != 0) {
        fn_83488ED8((ts4l_word)t9);
        t11 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 72);
        if ((ts4l_word)t11 != 0) {
            ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t11) + 0))) + 4))))((ts4l_word)t11, (ts4l_word)1);
        }
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 72) = (ts4l_word)0;
    }
    t17 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 76);
    p24 = (ts4l_word)t17;
    if ((ts4l_word)t17 != 0) {
        fn_83488ED8((ts4l_word)t17);
        t19 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 76);
        p23 = (ts4l_word)t19;
        if ((ts4l_word)t19 != 0) {
            t22 = ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t19) + 0))) + 4))))((ts4l_word)t19, (ts4l_word)1);
            p23 = (ts4l_word)t22;
        }
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 76) = (ts4l_word)0;
        p24 = (ts4l_word)p23;
    }
    return p24;
}

/* Loader_DLL.xex 0x834896C8: if_call_seq u32@0x4, lbl_83085988, fn_83112B88, u32@0x4, lbl_8308599C, fn_83112B88 */
ts4l_word ts4l_if_call_seq_u32_off4_834896C8(ts4l_word a0)
{
    ts4l_word p5;
    int t2;
    ts4l_word t4;

    t2 = fn_83112B88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 4)), (ts4l_word)(ts4l_word)lbl_83085988, (ts4l_word)(a0 + 8));
    p5 = (ts4l_word)t2;
    if ((int)t2 == 0) {
        t4 = fn_83112B88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 4)), (ts4l_word)(ts4l_word)lbl_8308599C, (ts4l_word)(a0 + 12));
        p5 = (ts4l_word)t4;
    }
    return p5;
}

/* Loader_DLL.xex 0x83489B10: if_call_seq lbl_830858E0, fn_833E1C00, fn_833E51C0, lbl_830858F8, fn_833E1938, u16@0x214 */
ts4l_word ts4l_if_call_seq_lbl_830858E0_83489B10(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    int t2;

    t1 = fn_833E1C00((ts4l_word)(ts4l_word)lbl_830858E0);
    t2 = fn_833E51C0((ts4l_word)a1, (ts4l_word)(ts4l_word)lbl_830858E0, (ts4l_word)t1);
    if ((int)t2 == 0) {
        fn_833E1938((ts4l_word)(a0 + 12), (ts4l_word)261, (ts4l_word)(ts4l_word)lbl_830858F8, (ts4l_word)(a0 + 1056), (ts4l_word)((t1 << 1) + a1));
        *(unsigned short *)((char *)(ts4l_word)(a0) + 532) = (unsigned short)0;
        return (a0 + 12);
    }
    return a1;
}

/* Loader_DLL.xex 0x83489EC8: call_seq fn_8311FCF0, u32@0x34, u32@0x1c, u32@0x20, u32@0x24, u32@0x28 */
ts4l_word ts4l_call_seq_fn_8311FCF0_83489EC8(ts4l_word a0, ts4l_word a1)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = fn_8311FCF0((ts4l_word)a0, (ts4l_word)(a0 + 52));
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 52);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 36) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 40) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 24) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 48) = (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 11048));
    return t1;
}

/* Loader_DLL.xex 0x8348A238: call_seq lbl_83085860, fn_833E1938, fn_83116BE8 */
ts4l_word ts4l_call_seq_lbl_83085860_8348A238(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word loc50[128];
    ts4l_word t2;

    (void)a2;
    (void)a3;
    fn_833E1938((ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)256, (ts4l_word)(ts4l_word)lbl_83085860, (ts4l_word)a1, (ts4l_word)a4, (ts4l_word)a5, (ts4l_word)a6, (ts4l_word)a7);
    *(unsigned short *)((char *)loc50 + 510) = (unsigned short)0;
    t2 = fn_83116BE8((ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)(a0 + 2236));
    return t2;
}

/* Loader_DLL.xex 0x8348A290: if_call_seq fn_8340BE68, u32@lbl_8352F688, lbl_8352F688, u32@0x4 */
ts4l_word ts4l_if_call_seq_fn_8340BE68_8348A290(void)
{
    ts4l_word t1;

    t1 = fn_8340BE68();
    if ((ts4l_word)t1 != 5 && (ts4l_word)t1 != 36) {
        return (*(ts4l_word *)((char *)(ts4l_word)((ts4l_word)lbl_8352F688) + 4));
    }
    return (*(ts4l_word *)lbl_8352F688);
}

/* Loader_DLL.xex 0x8348A2E8: get u32@0x0, fn_8311E240, u32@0x2ae8, vcall, u32@0x0, u32@0x0 */
ts4l_word ts4l_get_u32_off0_8348A2E8(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word loc50[4];
    ts4l_word t2;
    ts4l_word t5;
    ts4l_word t9;

    t2 = fn_8311E240((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a2) + 0)));
    ((ts4l_word (*)(ts4l_word, ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)(a0) + 10984))))((ts4l_word)a1, (ts4l_word)t2);
    t5 = *(ts4l_word *)((char *)(ts4l_word)(a1) + 0);
    fn_8311E1C8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a2) + 0)), (ts4l_word)t5, (ts4l_word)t2, (ts4l_word)(ts4l_word)&loc50[0]);
    t9 = fn_8311E288((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a2) + 0)));
    return t9;
}

/* Loader_DLL.xex 0x8348A500: if_get u32@0x8b0, fn_830A5410, u32@0x0, u32@0x18, vcall, lbl_830856E4 */
ts4l_word ts4l_if_get_u32_off8b0_8348A500(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p18;
    ts4l_word loc50[1];
    ts4l_word loc54[1];
    ts4l_word t1;
    ts4l_word t7;
    ts4l_word t8;
    ts4l_word t12;
    ts4l_word t14;
    ts4l_word t17;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 2224);
    if ((ts4l_word)t1 != 0) {
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t1) + 0))) + 24))))((ts4l_word)t1);
        fn_83119490((ts4l_word)(ts4l_word)lbl_830856E4, (ts4l_word)a1, (ts4l_word)0, (ts4l_word)(ts4l_word)&loc50[0]);
        t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 2224);
        t8 = loc50[0];
        fn_83119C60((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t7) + 4)), (ts4l_word)0, (ts4l_word)t8, (ts4l_word)253);
    } else {
        fn_830A5410((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)(ts4l_word)&loc50[0]);
    }
    t12 = loc50[0];
    loc54[0] = (ts4l_word)0;
    fn_830FF250((ts4l_word)t12, (ts4l_word)(ts4l_word)&loc54[0]);
    t14 = loc54[0];
    p18 = (ts4l_word)t14;
    if ((ts4l_word)t14 != 0) {
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 2224) = (ts4l_word)t14;
        t17 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t14) + 0))) + 16))))((ts4l_word)t14);
        p18 = (ts4l_word)t17;
    }
    return p18;
}

/* Loader_DLL.xex 0x8348A6E0: call_seq u32@0x98, fn_833E0E88, u32@0x9c, u32@0x98, fn_833E0E88, u32@0x9c */
ts4l_word ts4l_call_seq_u32_off98_8348A6E0(ts4l_word a0)
{
    ts4l_word t3;
    ts4l_word t4;

    fn_833E0E88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 152)));
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 156);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 152) = (ts4l_word)0;
    t4 = fn_833E0E88((ts4l_word)t3);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 156) = (ts4l_word)0;
    return t4;
}

/* Loader_DLL.xex 0x8348A858: call_seq u32@0x98, fn_833E0E88, u32@0x9c, u32@0x98, fn_833E0E88, u32@0x9c */
ts4l_word ts4l_call_seq_u32_off98_8348A858(ts4l_word a0)
{
    ts4l_word t3;
    ts4l_word t4;

    fn_833E0E88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 152)));
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 156);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 152) = (ts4l_word)0;
    t4 = fn_833E0E88((ts4l_word)t3);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 156) = (ts4l_word)0;
    return t4;
}

/* Loader_DLL.xex 0x8348A8A8: call_seq u32@0x0, u32@0x98, u32@0x9c, u32@0xa4, u32@0xa8, fn_833E3A30 */
ts4l_word ts4l_call_seq_u32_off0_8348A8A8(ts4l_word a0)
{
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 152) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 156) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 164) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 168) = (ts4l_word)0;
    fn_833E3A30((ts4l_word)(a0 + 4), (ts4l_word)0, (ts4l_word)52);
    fn_833E3A30((ts4l_word)(a0 + 56), (ts4l_word)0, (ts4l_word)96);
    return a0;
}

/* Loader_DLL.xex 0x8348AA28: call_seq u32@0x98, fn_833E0E88, u32@0x9c, u32@0x98, fn_833E0E88, u32@0x9c */
ts4l_word ts4l_call_seq_u32_off98_8348AA28(ts4l_word a0)
{
    ts4l_word t3;
    ts4l_word t6;

    fn_833E0E88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 152)));
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 156);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 152) = (ts4l_word)0;
    fn_833E0E88((ts4l_word)t3);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 156) = (ts4l_word)0;
    t6 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 160)));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 160) = (ts4l_word)-1;
    return t6;
}

/* Loader_DLL.xex 0x8348AC28: call_seq u32@0x98, fn_833E0E88, u32@0x9c, u32@0x98, fn_833E0E88, u32@0x9c */
ts4l_word ts4l_call_seq_u32_off98_8348AC28(ts4l_word a0)
{
    ts4l_word t3;
    ts4l_word t6;

    fn_833E0E88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 152)));
    t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 156);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 152) = (ts4l_word)0;
    fn_833E0E88((ts4l_word)t3);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 156) = (ts4l_word)0;
    t6 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 160)));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 160) = (ts4l_word)-1;
    return t6;
}

/* Loader_DLL.xex 0x8348AF10: call_seq u32@0x978, u32@0x974, fn_833E0E88, u32@0x978 */
ts4l_word ts4l_call_seq_u32_off978_8348AF10(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 2424);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 2420) = (ts4l_word)0;
    t2 = fn_833E0E88((ts4l_word)t1);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 2424) = (ts4l_word)0;
    return t2;
}

/* Loader_DLL.xex 0x8348B158: call_seq fn_83488AE0, fn_83109390 */
ts4l_word ts4l_call_seq_fn_83488AE0_8348B158(ts4l_word a0)
{
    ts4l_word loc50[4];
    ts4l_word loc60[8];
    ts4l_word t3;

    fn_83488AE0((ts4l_word)(ts4l_word)&loc60[0], (ts4l_word)(ts4l_word)&loc50[0]);
    fn_83109390((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc60[0]);
    t3 = loc50[0];
    return t3;
}

/* Loader_DLL.xex 0x8348B1A0: if_call_seq fn_83488B18, fn_83109390 */
ts4l_word ts4l_if_call_seq_fn_83488B18_8348B1A0(ts4l_word a0, ts4l_word a1, ts4l_word a2)
{
    ts4l_word loc50[4];
    ts4l_word loc60[8];
    int t2;
    int t4;
    float t5;
    float t6;

    fn_83488B18((ts4l_word)(ts4l_word)&loc60[0], (ts4l_word)(ts4l_word)&loc50[0]);
    t2 = fn_83109390((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc60[0]);
    if ((int)t2 >= 0) {
        t4 = loc60[2];
        if ((int)t4 == 0) {
            return ((2150629376) | 17);
        }
        t5 = *(float *)((char *)loc50 + 0);
        t6 = *(float *)((char *)loc50 + 4);
        *(float *)((char *)(ts4l_word)(a1) + 0) = t5;
        *(float *)((char *)(ts4l_word)(a2) + 0) = t6;
        return 0;
    }
    return t2;
}

/* Loader_DLL.xex 0x8348B210: call_seq fn_83488B50, fn_83109390 */
ts4l_word ts4l_call_seq_fn_83488B50_8348B210(ts4l_word a0, ts4l_word a1)
{
    ts4l_word loc50[4];
    ts4l_word loc60[8];
    ts4l_word t2;

    fn_83488B50((ts4l_word)(ts4l_word)&loc60[0], (ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)a1);
    t2 = fn_83109390((ts4l_word)a0, (ts4l_word)(ts4l_word)&loc60[0]);
    return t2;
}

/* Loader_DLL.xex 0x8348B298: call_seq fn_83488BE8, fn_830FFB68, fn_83109390 */
ts4l_word ts4l_call_seq_fn_83488BE8_8348B298(ts4l_word a0, ts4l_word a1)
{
    ts4l_word loc70[12];
    ts4l_word loc50[8];
    ts4l_word t2;
    ts4l_word t3;

    fn_83488BE8((ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)(ts4l_word)&loc70[0], (ts4l_word)a1);
    t2 = fn_830FFB68((ts4l_word)a0);
    t3 = fn_83109390((ts4l_word)t2, (ts4l_word)(ts4l_word)&loc50[0]);
    return t3;
}

/* Loader_DLL.xex 0x8348B2E0: if_call_seq u32@0x4, lbl_83085E64, u32@0x0, fn_833E0E88, u32@0x4, u32@0x8 */
ts4l_word ts4l_if_call_seq_u32_off4_8348B2E0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t5;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E64;
    if ((ts4l_word)t1 != 0) {
        fn_833E0E88((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
    p6 = (ts4l_word)t4;
    if ((ts4l_word)t4 != 0) {
        t5 = fn_833E1758((ts4l_word)t4);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)0;
        p6 = (ts4l_word)t5;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E48;
    return p6;
}

/* Loader_DLL.xex 0x8348B370: call_seq lbl_83085E60, u32@0x0, fn_8340AA20, lbl_83085E48, u32@0x0 */
ts4l_word ts4l_call_seq_lbl_83085E60_8348B370(ts4l_word a0)
{
    ts4l_word t1;

    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E60;
    t1 = fn_8340AA20((ts4l_word)(a0 + 4), (ts4l_word)0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E48;
    return t1;
}

/* Loader_DLL.xex 0x8348B508: if_call_seq u8@0x18, lbl_83085E58, u32@0x0, fn_8340AA20, u32@0x14, lbl_83085E40 */
ts4l_word ts4l_if_call_seq_u8_off18_8348B508(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    unsigned char t1;
    ts4l_word t4;
    ts4l_word t7;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    t1 = *(unsigned char *)((char *)(ts4l_word)(a0) + 24);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E58;
    if ((ts4l_word)t1 != 0) {
        fn_8340AA20((ts4l_word)(a0 + 336), (ts4l_word)0);
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    fn_8340A360((ts4l_word)t4);
    t7 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)));
    return t7;
}

/* Loader_DLL.xex 0x8348B570: if_call_seq u32@0x1c, lbl_83085E50, u32@0x0, fn_833E1758, u32@0x1c, u32@0x14 */
ts4l_word ts4l_if_call_seq_u32_off1c_8348B570(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t7;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E50;
    if ((ts4l_word)t1 != 0) {
        fn_833E1758((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    }
    t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    fn_8340A360((ts4l_word)t4);
    t7 = fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)));
    return t7;
}

/* Loader_DLL.xex 0x8348B5D8: call_seq lbl_83085E40, u8@0x10, u32@0x0, u32@0x4, fn_8340D1C8, u32@0x8 */
ts4l_word ts4l_call_seq_lbl_83085E40_8348B5D8(ts4l_word a0)
{
    ts4l_word t1;
    ts4l_word t2;

    *(unsigned char *)((char *)(ts4l_word)(a0) + 16) = (unsigned char)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E40;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    t1 = fn_8340D1C8((ts4l_word)0, (ts4l_word)0, (ts4l_word)0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 8) = (ts4l_word)t1;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)0;
    t2 = fn_8340CEF0((ts4l_word)0, (ts4l_word)0, (ts4l_word)0, (ts4l_word)0);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)t2;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E50;
    return a0;
}

/* Loader_DLL.xex 0x8348BCB0: if_call_seq u32@0x0, u32@0x64, u32@0x48, u32@0x48, u8@0x10, u8@0x10 */
ts4l_word ts4l_if_call_seq_u32_off0_8348BCB0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word t1;
    ts4l_word t3;
    ts4l_word t8;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)1;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 100);
    if ((ts4l_word)a1 == (ts4l_word)t1) {
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 72);
        if ((ts4l_word)t3 != 0 && (ts4l_word)(*(unsigned char *)((char *)(ts4l_word)(t3) + 16)) == 0) {
            *(unsigned char *)((char *)(ts4l_word)(t3) + 16) = (unsigned char)1;
            fn_8340AED8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t3) + 20)));
        }
        t8 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 68);
        if ((ts4l_word)t8 != 0 && (ts4l_word)(*(unsigned char *)((char *)(ts4l_word)(t8) + 16)) == 0) {
            *(unsigned char *)((char *)(ts4l_word)(t8) + 16) = (unsigned char)1;
            fn_8340AED8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(t8) + 20)));
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x8348BD40: call_seq u32@0x4, lbl_830859CC, fn_83112B88, u32@0x4, lbl_830859DC, fn_83112B88 */
ts4l_word ts4l_call_seq_u32_off4_8348BD40(ts4l_word a0)
{
    ts4l_word loc50[4];
    ts4l_word t7;
    ts4l_word t9;

    fn_83112B88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 4)), (ts4l_word)(ts4l_word)lbl_830859CC, (ts4l_word)(a0 + 100));
    fn_83112B88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 4)), (ts4l_word)(ts4l_word)lbl_830859DC, (ts4l_word)(a0 + 104));
    fn_83112B88((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 4)), (ts4l_word)(ts4l_word)lbl_830859F4, (ts4l_word)(a0 + 108));
    t7 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 4);
    loc50[0] = (ts4l_word)0;
    fn_83112B88((ts4l_word)t7, (ts4l_word)(ts4l_word)lbl_83085A18, (ts4l_word)(ts4l_word)&loc50[0]);
    t9 = loc50[0];
    fn_831137A0((ts4l_word)t9, (ts4l_word)(ts4l_word)lbl_83085A40);
    return 0;
}

/* Loader_DLL.xex 0x8348BF40: if_call_seq u32@0x1c, fn_8321DCF0, u32@0x1c, fn_8321D5F8, u32@0x1c, u32@0x20 */
ts4l_word ts4l_if_call_seq_u32_off1c_8348BF40(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t6;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    p5 = (ts4l_word)t1;
    if ((ts4l_word)t1 != 0) {
        fn_8321DCF0((ts4l_word)t1, (ts4l_word)0);
        t4 = fn_8321D5F8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 28)));
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
        p5 = (ts4l_word)t4;
    }
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    if ((ts4l_word)t6 != 0) {
        *(unsigned char *)((char *)(ts4l_word)(t6) + 16) = (unsigned char)1;
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    }
    return p5;
}

/* Loader_DLL.xex 0x8348BFB0: if_get u32@0x14, lbl_83085E9C, u32@0x0, u32@0x0, u32@0x8, vcall */
ts4l_word ts4l_if_get_u32_off14_8348BFB0(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p10;
    ts4l_word t1;
    ts4l_word t6;
    ts4l_word t9;
    ts4l_word t11;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 20);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085E9C;
    if ((ts4l_word)t1 != 0) {
        ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t1) + 0))) + 8))))((ts4l_word)t1);
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 20) = (ts4l_word)0;
    }
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    p10 = (ts4l_word)t6;
    if ((ts4l_word)t6 != 0) {
        fn_8321DCF0((ts4l_word)t6, (ts4l_word)0);
        t9 = fn_8321D5F8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 28)));
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
        p10 = (ts4l_word)t9;
    }
    t11 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    if ((ts4l_word)t11 != 0) {
        *(unsigned char *)((char *)(ts4l_word)(t11) + 16) = (unsigned char)1;
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085DFC;
    return p10;
}

/* Loader_DLL.xex 0x8348C410: get fn_8348C2E0, u32@0x0, u32@0x8, vcall, fn_8311F9F8 */
ts4l_word ts4l_get_fn_8348C2E0_8348C410(ts4l_word a0)
{
    ts4l_word t4;
    ts4l_word t5;

    fn_8348C2E0((ts4l_word)(a0 + 4));
    t4 = ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 0))) + 8))))((ts4l_word)a0);
    t5 = fn_8311F9F8((ts4l_word)t4);
    return t5;
}

/* Loader_DLL.xex 0x8348C5B0: call_seq lbl_83084CD4, fn_8310D380, lbl_83084CA8, fn_8310D380, lbl_83084C80, fn_8310D380 */
ts4l_word ts4l_call_seq_lbl_83084CD4_8348C5B0(void)
{
    ts4l_word t4;

    fn_8310D380((ts4l_word)(ts4l_word)lbl_83084CD4);
    fn_8310D380((ts4l_word)(ts4l_word)lbl_83084CA8);
    fn_8310D380((ts4l_word)(ts4l_word)lbl_83084C80);
    t4 = fn_8310D380((ts4l_word)(ts4l_word)lbl_83084C60);
    fn_8321CB30((ts4l_word)t4);
    return 0;
}

/* Loader_DLL.xex 0x8348C608: if_call_seq u32@0xc, fn_8314DB70, u32@0xc, fn_83488A70, u32@0x8, fn_83109390 */
ts4l_word ts4l_if_call_seq_u32_offc_8348C608(ts4l_word a0)
{
    ts4l_word p11;
    ts4l_word loc70[8];
    ts4l_word loc50[8];
    int t2;
    ts4l_word t10;

    t2 = fn_8314DB70((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 12)), (ts4l_word)(4278190080));
    p11 = (ts4l_word)t2;
    if ((int)t2 >= 0) {
        fn_83488A70((ts4l_word)(ts4l_word)&loc50[0], (ts4l_word)(ts4l_word)&loc70[0], (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 12)));
        fn_83109390((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)), (ts4l_word)(ts4l_word)&loc50[0]);
        fn_8314DB98((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 12)));
        t10 = fn_8314DC00((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 12)), (ts4l_word)0, (ts4l_word)0, (ts4l_word)0);
        p11 = (ts4l_word)t10;
    }
    return p11;
}

/* Loader_DLL.xex 0x8348CE50: if_call_seq u32@lbl_83544EB8, fn_83489908, fn_833E0AB0, fn_8348BBD8, u32@0x0, fn_8348B8D8 */
ts4l_word ts4l_if_call_seq_u32_lbl_83544EB8_8348CE50(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p5;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t6;

    t2 = fn_83489908((ts4l_word)((*(ts4l_word *)lbl_83544EB8) + 212), (ts4l_word)a0);
    t3 = fn_833E0AB0((ts4l_word)56);
    if ((ts4l_word)t3 != 0) {
        t4 = fn_8348BBD8((ts4l_word)t3, (ts4l_word)t2);
        p5 = (ts4l_word)t4;
    } else {
        p5 = (ts4l_word)0;
    }
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)p5;
    t6 = fn_8348B8D8((ts4l_word)p5);
    return t6;
}

/* Loader_DLL.xex 0x8348CEE0: if_call_seq lbl_83544EC0, fn_8348CDB8, lbl_83084B80, u32@lbl_83544EB8, fn_83489908, fn_833E0AB0 */
ts4l_word ts4l_if_call_seq_lbl_83544EC0_8348CEE0(void)
{
    ts4l_word p6;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t7;

    fn_8348CDB8((ts4l_word)(ts4l_word)lbl_83544EC0);
    t3 = fn_83489908((ts4l_word)((*(ts4l_word *)lbl_83544EB8) + 212), (ts4l_word)(ts4l_word)lbl_83084B80);
    t4 = fn_833E0AB0((ts4l_word)56);
    if ((ts4l_word)t4 != 0) {
        t5 = fn_8348BBD8((ts4l_word)t4, (ts4l_word)t3);
        p6 = (ts4l_word)t5;
    } else {
        p6 = (ts4l_word)0;
    }
    *(ts4l_word *)((char *)(ts4l_word)((ts4l_word)lbl_83544EC0) + 0) = (ts4l_word)p6;
    t7 = fn_8348B8D8((ts4l_word)p6);
    return t7;
}

/* Loader_DLL.xex 0x8348CF80: if_call_seq lbl_83544EBC, fn_8348CDB8, lbl_83084B28, u32@lbl_83544EB8, fn_83489908, fn_833E0AB0 */
ts4l_word ts4l_if_call_seq_lbl_83544EBC_8348CF80(void)
{
    ts4l_word p6;
    ts4l_word t3;
    ts4l_word t4;
    ts4l_word t5;
    ts4l_word t7;

    fn_8348CDB8((ts4l_word)(ts4l_word)lbl_83544EBC);
    t3 = fn_83489908((ts4l_word)((*(ts4l_word *)lbl_83544EB8) + 212), (ts4l_word)(ts4l_word)lbl_83084B28);
    t4 = fn_833E0AB0((ts4l_word)56);
    if ((ts4l_word)t4 != 0) {
        t5 = fn_8348BBD8((ts4l_word)t4, (ts4l_word)t3);
        p6 = (ts4l_word)t5;
    } else {
        p6 = (ts4l_word)0;
    }
    *(ts4l_word *)((char *)(ts4l_word)((ts4l_word)lbl_83544EBC) + 0) = (ts4l_word)p6;
    t7 = fn_8348B8D8((ts4l_word)p6);
    return t7;
}

/* Loader_DLL.xex 0x8348DB28: if_call_seq u8@0x34, fn_8348D2C8, fn_8348D9F0, u32@0x8, fn_8340CE50, u32@0xc */
ts4l_word ts4l_if_call_seq_u8_off34_8348DB28(ts4l_word a0)
{
    unsigned char t1;
    ts4l_word t9;

    t1 = *(unsigned char *)((char *)(ts4l_word)(a0) + 52);
    if ((ts4l_word)t1 != 0) {
        fn_8348D9F0();
    } else {
        fn_8348D2C8();
    }
    fn_8340CE50((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8)), (ts4l_word)-1);
    fn_8340A360((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 12)));
    t9 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 12) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)2;
    fn_8340D0D8((ts4l_word)t9);
    return 0;
}

/* Loader_DLL.xex 0x8348E538: if_get fn_833E0AB0, u32@0x10, u32@0xc, u32@0x8, lbl_83085F20, u32@0x4 */
ts4l_word ts4l_if_get_fn_833E0AB0_8348E538(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t3;
    ts4l_word t4;

    t1 = fn_833E0AB0((ts4l_word)28);
    if ((ts4l_word)t1 != 0) {
        t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 16);
        t3 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 12);
        t4 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 4) = (ts4l_word)0;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 0) = (ts4l_word)(ts4l_word)lbl_83085F20;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 20) = (ts4l_word)0;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 12) = (ts4l_word)t3;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 8) = (ts4l_word)t4;
        *(ts4l_word *)((char *)(ts4l_word)(t1) + 16) = (ts4l_word)t2;
        p5 = (ts4l_word)t1;
    } else {
        p5 = (ts4l_word)0;
    }
    ((ts4l_word (*)(ts4l_word))((*(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(p5) + 0))) + 0))))((ts4l_word)p5);
    *(ts4l_word *)((char *)(ts4l_word)(a1) + 0) = (ts4l_word)p5;
    return 0;
}

/* Loader_DLL.xex 0x8348FAB8: if_call_seq u32@0x1c, fn_8321DCF0, u32@0x1c, fn_8321D5F8, u32@0x1c, u32@0x20 */
ts4l_word ts4l_if_call_seq_u32_off1c_8348FAB8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t4;
    ts4l_word t6;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 28);
    p5 = (ts4l_word)t1;
    if ((ts4l_word)t1 != 0) {
        fn_8321DCF0((ts4l_word)t1, (ts4l_word)0);
        t4 = fn_8321D5F8((ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 28)));
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 28) = (ts4l_word)0;
        p5 = (ts4l_word)t4;
    }
    t6 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 32);
    if ((ts4l_word)t6 != 0) {
        *(unsigned char *)((char *)(ts4l_word)(t6) + 16) = (unsigned char)1;
        *(ts4l_word *)((char *)(ts4l_word)(a0) + 32) = (ts4l_word)0;
    }
    if (((ts4l_word)a1 != 0 && (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 0)) == 8) && (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a1) + 4)) == (ts4l_word)(*(ts4l_word *)((char *)(ts4l_word)(a0) + 8))) {
        *(ts4l_word *)((char *)(ts4l_word)(a2) + 0) = (ts4l_word)1;
        fn_8348FA40((ts4l_word)p5);
    }
    return 0;
}

/* Loader_DLL.xex 0x8348FDD8: if_call_seq fn_8340CE98, u32@0x8, u32@lbl_83544EB8, fn_8348E990 */
ts4l_word ts4l_if_call_seq_fn_8340CE98_8348FDD8(ts4l_word a0)
{
    ts4l_word p5;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t4;

    t1 = fn_8340CE98();
    t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 8);
    p5 = (ts4l_word)t1;
    if ((ts4l_word)t1 > (ts4l_word)(t2 + 4000)) {
        t4 = fn_8348E990((ts4l_word)((*(ts4l_word *)lbl_83544EB8) + 144), (ts4l_word)1, (ts4l_word)1);
        p5 = (ts4l_word)t4;
    }
    return p5;
}

/* Loader_DLL.xex 0x8348FE30: if_call_seq fn_83489908, u32@0xc, u32@0x8, ts4l_if_call_seq_u32_off0_830A1C78, u32@0xc, u32@-0x14 */
ts4l_word ts4l_if_call_seq_fn_83489908_8348FE30(ts4l_word a0, ts4l_word a1)
{
    ts4l_word p6;
    ts4l_word t1;
    ts4l_word t2;
    ts4l_word t4;

    t1 = fn_83489908();
    p6 = (ts4l_word)t1;
    if ((ts4l_word)t1 == 0) {
        t2 = *(ts4l_word *)((char *)(ts4l_word)(a0) + 12);
        t4 = ts4l_if_call_seq_u32_off0_830A1C78((ts4l_word)(a0 + 8), (ts4l_word)(((int)(t2 - (*(ts4l_word *)((char *)(ts4l_word)(a0) + 8))) / (int)20) + 1));
        *(ts4l_word *)((char *)(ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(a0) + 12))) + -20) = (ts4l_word)a1;
        p6 = (ts4l_word)t4;
    }
    return p6;
}

/* Loader_DLL.xex 0x83490318: call_seq lbl_83085ED4, u32@0x4, u32@0x0, u32@0x38, u32@0x3c, u32@0x40 */
ts4l_word ts4l_call_seq_lbl_83085ED4_83490318(ts4l_word a0)
{
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 4) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 0) = (ts4l_word)(ts4l_word)lbl_83085ED4;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 56) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 60) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 64) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 68) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 72) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 76) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 80) = (ts4l_word)0;
    fn_830A3590((ts4l_word)(a0 + 84));
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 100) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 104) = (ts4l_word)0;
    *(ts4l_word *)((char *)(ts4l_word)(a0) + 108) = (ts4l_word)0;
    return a0;
}

/* Loader_DLL.xex 0x83492148: if_call_seq u32@lbl_83544EB8, u8@0x948, u32@0x970, fn_830A0210, fn_83492080, lbl_83544EC0 */
ts4l_word ts4l_if_call_seq_u32_lbl_83544EB8_83492148(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6)
{
    ts4l_word p9;
    ts4l_word t1;
    unsigned char t2;
    ts4l_word t7;
    ts4l_word t8;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4l_word *)lbl_83544EB8;
    t2 = *(unsigned char *)((char *)(ts4l_word)(t1) + 2376);
    if ((ts4l_word)t2 == 0) {
        fn_830A0210((ts4l_word)((*(ts4l_word *)((char *)(ts4l_word)(t1) + 2416)) + 304));
    }
    fn_83492080((ts4l_word)a0);
    t7 = *(ts4l_word *)lbl_83544EC0;
    p9 = (ts4l_word)(ts4l_word)lbl_83544EC0;
    if ((ts4l_word)t7 != 0) {
        t8 = fn_8348CDB8((ts4l_word)(ts4l_word)lbl_83544EC0);
        p9 = (ts4l_word)t8;
    }
    return p9;
}

/* Loader_DLL.xex 0x83492808: if_call_seq u32@lbl_83544EC4, fn_830AACF0, u32@lbl_83544EC8, u32@lbl_83544EC4, fn_830B95A8, u32@lbl_83544EC8 */
ts4l_word ts4l_if_call_seq_u32_lbl_83544EC4_83492808(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5, ts4l_word a6, ts4l_word a7)
{
    ts4l_word p11;
    ts4l_word t1;
    ts4l_word t3;
    ts4l_word t10;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4l_word *)lbl_83544EC4;
    p11 = (ts4l_word)t1;
    if ((ts4l_word)t1 != 0) {
        fn_830AACF0((ts4l_word)t1);
        t3 = *(ts4l_word *)lbl_83544EC8;
        if ((ts4l_word)t3 != 0) {
            fn_830B95A8((ts4l_word)(*(ts4l_word *)lbl_83544EC4), (ts4l_word)t3);
            ts4l_if_atomic_interlocked_dec_830AF1B8((ts4l_word)(*(ts4l_word *)lbl_83544EC8));
        }
        t10 = ts4l_if_atomic_interlocked_dec_830AAAE8((ts4l_word)(*(ts4l_word *)lbl_83544EC4));
        *(ts4l_word *)lbl_83544EC4 = (ts4l_word)0;
        p11 = (ts4l_word)t10;
    }
    return p11;
}

/* Loader_DLL.xex 0x83492878: if_call_seq fn_83488D10, lbl_83544EBC, u32@lbl_83544EBC, fn_8348CDB8, lbl_83544EC0, u32@lbl_83544EC0 */
ts4l_word ts4l_if_call_seq_fn_83488D10_83492878(void)
{
    ts4l_word p18;
    ts4l_word t2;
    ts4l_word t5;
    ts4l_word t8;
    ts4l_word t10;
    ts4l_word t17;

    fn_83488D10();
    t2 = *(ts4l_word *)lbl_83544EBC;
    if ((ts4l_word)t2 != 0) {
        fn_8348CDB8((ts4l_word)(ts4l_word)lbl_83544EBC);
    }
    t5 = *(ts4l_word *)lbl_83544EC0;
    if ((ts4l_word)t5 != 0) {
        fn_8348CDB8((ts4l_word)(ts4l_word)lbl_83544EC0);
    }
    t8 = *(ts4l_word *)lbl_83544EC4;
    p18 = (ts4l_word)t8;
    if ((ts4l_word)t8 != 0) {
        fn_830AACF0((ts4l_word)t8);
        t10 = *(ts4l_word *)lbl_83544EC8;
        if ((ts4l_word)t10 != 0) {
            fn_830B95A8((ts4l_word)(*(ts4l_word *)lbl_83544EC4), (ts4l_word)t10);
            ts4l_if_atomic_interlocked_dec_830AF1B8((ts4l_word)(*(ts4l_word *)lbl_83544EC8));
        }
        t17 = ts4l_if_atomic_interlocked_dec_830AAAE8((ts4l_word)(*(ts4l_word *)lbl_83544EC4));
        *(ts4l_word *)lbl_83544EC4 = (ts4l_word)0;
        p18 = (ts4l_word)t17;
    }
    return p18;
}

/* Loader_DLL.xex 0x8349C948: call_seq fn_832FA240, fn_832FA130 */
ts4l_word ts4l_call_seq_fn_832FA240_8349C948(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    ts4l_word t2;

    fn_832FA240((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)((a4 << 4) + a1), (ts4l_word)8, (ts4l_word)a4);
    t2 = fn_832FA130((ts4l_word)(a0 + 512), (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)8, (ts4l_word)a5);
    return t2;
}

/* Loader_DLL.xex 0x8349C9E8: call_seq fn_832F9F60, fn_832F9DB0 */
ts4l_word ts4l_call_seq_fn_832F9F60_8349C9E8(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    ts4l_word t2;

    fn_832F9F60((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)((a4 << 3) + a1), (ts4l_word)8, (ts4l_word)a4);
    t2 = fn_832F9DB0((ts4l_word)(a0 + 512), (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)8, (ts4l_word)a5);
    return t2;
}

/* Loader_DLL.xex 0x8349CA38: call_seq fn_832F9F60, fn_832F9DB0 */
ts4l_word ts4l_call_seq_fn_832F9F60_8349CA38(ts4l_word a0, ts4l_word a1, ts4l_word a2, ts4l_word a3, ts4l_word a4, ts4l_word a5)
{
    ts4l_word t2;

    fn_832F9F60((ts4l_word)a0, (ts4l_word)a1, (ts4l_word)(a1 + a4), (ts4l_word)8, (ts4l_word)(a4 << 1));
    t2 = fn_832F9DB0((ts4l_word)(a0 + 512), (ts4l_word)a2, (ts4l_word)a3, (ts4l_word)8, (ts4l_word)a5);
    return t2;
}

/* Loader_DLL.xex 0x8349E888: if_get u32@0x4, u16@0x32, u32@0x160, u16@0x2, u32@0x160, u16@-0x2 */
ts4l_word ts4l_if_get_u32_off4_8349E888(ts4l_word a0, int a1, int a2, ts4l_word a3)
{
    ts4l_word p5;
    ts4l_word t1;
    unsigned short t9;

    t1 = *(ts4l_word *)((char *)(ts4l_word)(a3) + 4);
    p5 = (ts4l_word)0;
    if ((int)a2 != 0 && (ts4l_word)(*(unsigned short *)((char *)(ts4l_word)((((t1 - (((*(unsigned short *)((char *)(ts4l_word)(a0) + 50))) >> 1)) << 2) + (*(ts4l_word *)((char *)(ts4l_word)(a0) + 352)))) + 2)) == 16384) {
        p5 = (ts4l_word)1;
    }
    if ((int)a1 == 0) {
        return p5;
    }
    t9 = *(unsigned short *)((char *)(ts4l_word)(((*(ts4l_word *)((char *)(ts4l_word)(a0) + 352)) + (t1 << 2))) + -2);
    if ((ts4l_word)t9 != 16384) {
        return p5;
    }
    return 1;
}
