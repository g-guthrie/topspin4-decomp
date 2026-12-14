/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (default.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char __imp_ExLoadedCommandLine[];
extern char __imp_KeDebugMonitorData[];
extern char __imp_KeTimeStampBundle[];
extern char __imp_XexExecutableModuleHandle[];
ts4_word ts4d_if_get_u32_off0_82025EC8(ts4_word a0, ts4_word a1);
extern char lbl_820005EC[];
extern char lbl_820005F4[];
extern char lbl_82001F40[];
extern char lbl_820301E0[];
extern char lbl_820301F0[];
extern char lbl_820305DC[];
extern char lbl_820305F8[];
extern char lbl_82030630[];
extern char lbl_820306B0[];
extern char lbl_820306CC[];
extern char lbl_820306DC[];
extern char lbl_820306EC[];
extern char lbl_82030DD8[];
extern char lbl_82030F24[];
extern char lbl_82030F28[];
extern char lbl_82030F78[];
extern char lbl_82030F7C[];
extern char lbl_82030F90[];
extern char lbl_82033D8C[];
ts4_word ExAllocatePoolTypeWithTag();
ts4_word ExFreePool();
ts4_word ExRegisterTitleTerminateNotification();
ts4_word HalReturnToFirmware();
ts4_word IoCompleteRequest();
ts4_word IoDeleteDevice();
ts4_word IoRemoveShareAccess();
ts4_word KeBugCheck();
ts4_word KeEnterCriticalRegion();
ts4_word KeLeaveCriticalRegion();
ts4_word KeResetEvent();
ts4_word KeSetEvent();
ts4_word KeTlsFree();
ts4_word KeWaitForSingleObject();
ts4_word MmAllocatePhysicalMemoryEx();
ts4_word MmFreePhysicalMemory();
ts4_word NtClose();
ts4_word NtWaitForSingleObjectEx();
ts4_word NtWriteFile();
ts4_word ObDereferenceObject();
ts4_word RtlEnterCriticalSection();
ts4_word RtlImageXexHeaderField();
ts4_word RtlInitAnsiString();
ts4_word RtlLeaveCriticalSection();
ts4_word RtlNtStatusToDosError();
ts4_word XexLoadImage();
ts4_word XexUnloadImage();
ts4_word fn_820101A8();
ts4_word fn_82010480();
ts4_word fn_82010940();
ts4_word fn_82010B18();
ts4_word ts4d_set_u32_lbl_82030780_82010C08();
ts4_word fn_820110A0();
ts4_word fn_82011278();
ts4_word ts4d_set_u32_lbl_82030794_820113C0();
ts4_word ts4d_loop_call_seq_lbl_820301F8_82011408();
ts4_word ts4d_addr_lbl_820301F8_82011478();
ts4_word ts4d_if_call_seq_lbl_820301F8_820116F8();
ts4_word ts4d_addr_fn_82011760_820117B8();
ts4_word ts4d_set_u32_lbl_82030924_820117D0();
ts4_word fn_82011ED0();
ts4_word fn_82013CA0();
ts4_word ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8();
ts4_word ts4d_tailcall_fn_8201D828_8201D4E8();
ts4_word fn_8201D840();
ts4_word fn_8201D878();
ts4_word ts4d_tailcall_fn_8201D840_8201D908();
ts4_word fn_8201E5E8();
ts4_word fn_8201F380();
ts4_word fn_820203F0();
ts4_word fn_82021900();
ts4_word fn_82022478();
ts4_word fn_82022890();
ts4_word fn_82022910();
ts4_word fn_82022B98();
ts4_word fn_82024B18();
ts4_word fn_82024CA8();
ts4_word ts4d_if_call_seq_NtSetEvent_820259C8();
ts4_word fn_82025E60();
ts4_word fn_82026130();
ts4_word ts4d_get_u16_off0_82026260();
ts4_word fn_82026270();
ts4_word fn_820278D0();
ts4_word ts4d_if_get_u32_lbl_82030630_82027A58();
ts4_word ts4d_call_seq_u32_off38_82027BA0();
ts4_word ts4d_crt_nh_malloc_82010208();
ts4_word ts4d_lookup_pair_table_22_82010B48();

/* default.xex 0x82010000: fn  */
void ts4d_fn_82010000(void)
{
    return;
}

/* default.xex 0x82010460: tailcall fn_820101A8 */
ts4_word ts4d_tailcall_fn_820101A8_82010460(ts4_word a0)
{
    return fn_820101A8((ts4_word)a0);
}

/* default.xex 0x82010468: if_get u32@0x4, lbl_820005F4 */
ts4_word ts4d_if_get_u32_off4_82010468(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t1 != 0) {
        return t1;
    }
    return (ts4_word)lbl_820005F4;
}

/* default.xex 0x820104F0: if_call_seq u8@0x8, u8@0x8, u32@0x4, fn_820101A8, u8@0x8, u32@0x4 */
ts4_word ts4d_if_call_seq_u8_off8_820104F0(ts4_word a0, ts4_word a1)
{
    unsigned char t2;
    unsigned char t6;

    if ((ts4_word)a0 != (ts4_word)a1) {
        t2 = *(unsigned char *)((char *)(ts4_word)(a0) + 8);
        if ((ts4_word)t2 != 0) {
            fn_820101A8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
        }
        *(unsigned char *)((char *)(ts4_word)(a0) + 8) = (unsigned char)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
        t6 = *(unsigned char *)((char *)(ts4_word)(a1) + 8);
        if ((ts4_word)t6 != 0) {
            fn_82010480((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4)));
        } else {
            *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4));
        }
    }
    return a0;
}

/* default.xex 0x82010578: if_call_seq u8@0x8, lbl_820005EC, u32@0x0, u32@0x4, fn_820101A8, u32@0x4 */
ts4_word ts4d_if_call_seq_u8_off8_82010578(ts4_word a0)
{
    ts4_word p4;
    unsigned char t1;
    ts4_word t3;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_820005EC;
    p4 = (ts4_word)a0;
    if ((ts4_word)t1 != 0) {
        t3 = fn_820101A8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
        p4 = (ts4_word)t3;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(unsigned char *)((char *)(ts4_word)(a0) + 8) = (unsigned char)0;
    return p4;
}

/* default.xex 0x82010850: if_call_seq fn_820110A0, lbl_820301E0 */
ts4_word ts4d_if_call_seq_fn_820110A0_82010850(void)
{
    ts4_word p2;
    ts4_word t1;

    t1 = fn_820110A0();
    if ((ts4_word)t1 == 0) {
        p2 = (ts4_word)(ts4_word)lbl_820301E0;
    } else {
        p2 = (ts4_word)(t1 + 8);
    }
    return p2;
}

/* default.xex 0x82010888: tailcall KeBugCheck */
ts4_word ts4d_tailcall_KeBugCheck_82010888(void)
{
    return KeBugCheck((ts4_word)0);
}

/* default.xex 0x82010890: tailcall ts4d_if_call_seq_lbl_820301F8_820116F8 */
ts4_word ts4d_tailcall_fn_820116F8_82010890(void)
{
    return ts4d_if_call_seq_lbl_820301F8_820116F8((ts4_word)8);
}

/* default.xex 0x82010898: tailcall ts4d_addr_lbl_820301F8_82011478 */
ts4_word ts4d_tailcall_fn_82011478_82010898(void)
{
    return ts4d_addr_lbl_820301F8_82011478((ts4_word)8);
}

/* default.xex 0x820108A0: call_seq ts4d_set_u32_lbl_82030780_82010C08, ts4d_set_u32_lbl_82030794_820113C0, ts4d_set_u32_lbl_82030924_820117D0, ts4d_addr_fn_82011760_820117B8 */
ts4_word ts4d_call_seq_fn_82010C08_820108A0(void)
{
    ts4_word t4;

    ts4d_set_u32_lbl_82030780_82010C08((ts4_word)0);
    ts4d_set_u32_lbl_82030794_820113C0((ts4_word)0);
    ts4d_set_u32_lbl_82030924_820117D0((ts4_word)0);
    t4 = ts4d_addr_fn_82011760_820117B8((ts4_word)0);
    return t4;
}

/* default.xex 0x82010B08: tailcall fn_82010940 */
ts4_word ts4d_tailcall_fn_82010940_82010B08(void)
{
    return fn_82010940((ts4_word)0, (ts4_word)1);
}

/* default.xex 0x82010B90: if_call_seq ts4d_lookup_pair_table_22_82010B48, ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8 */
ts4_word ts4d_if_call_seq_ts4d_lookup_pair_table_22_82010B48_82010B90(ts4_word a0)
{
    ts4_word p3;
    ts4_word t1;
    ts4_word t2;

    t1 = ts4d_lookup_pair_table_22_82010B48((ts4_word)a0);
    p3 = (ts4_word)t1;
    if ((ts4_word)t1 != 0) {
        t2 = ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8((ts4_word)t1);
        p3 = (ts4_word)t2;
    }
    return p3;
}

/* default.xex 0x82010BC0: if_call_seq ts4d_lookup_pair_table_22_82010B48, ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8, ts4d_lookup_pair_table_22_82010B48, ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8 */
ts4_word ts4d_if_call_seq_ts4d_lookup_pair_table_22_82010B48_82010BC0(void)
{
    ts4_word p6;
    ts4_word t1;
    ts4_word t4;
    ts4_word t5;

    t1 = ts4d_lookup_pair_table_22_82010B48((ts4_word)252);
    if ((ts4_word)t1 != 0) {
        ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8((ts4_word)t1);
    }
    t4 = ts4d_lookup_pair_table_22_82010B48((ts4_word)255);
    p6 = (ts4_word)t4;
    if ((ts4_word)t4 != 0) {
        t5 = ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8((ts4_word)t4);
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* default.xex 0x82011058: if_call_seq u32@lbl_820301F0, KeTlsFree, u32@lbl_820301F0, ts4d_loop_call_seq_lbl_820301F8_82011408 */
ts4_word ts4d_if_call_seq_u32_lbl_820301F0_82011058(void)
{
    ts4_word p3;
    int t1;
    ts4_word t2;
    ts4_word t4;

    t1 = *(ts4_word *)lbl_820301F0;
    p3 = (ts4_word)t1;
    if ((int)t1 != -1) {
        t2 = KeTlsFree((ts4_word)t1);
        *(ts4_word *)lbl_820301F0 = (ts4_word)-1;
        p3 = (ts4_word)t2;
    }
    t4 = ts4d_loop_call_seq_lbl_820301F8_82011408((ts4_word)p3);
    return t4;
}

/* default.xex 0x82011178: if_call_seq fn_820110A0, fn_82010B18 */
ts4_word ts4d_if_call_seq_fn_820110A0_82011178(void)
{
    ts4_word t1;

    t1 = fn_820110A0();
    if ((int)t1 == 0) {
        fn_82010B18((ts4_word)16);
    }
    return t1;
}

/* default.xex 0x82011EB8: if_tailcall fn_82011278 */
ts4_word ts4d_if_tailcall_fn_82011278_82011EB8(int a0)
{
    if ((int)a0 != 0) {
        return a0;
    }
    return fn_82011278((ts4_word)a0);
}

/* default.xex 0x82012398: if_call_seq XexUnloadImage, ts4d_tailcall_fn_8201D840_8201D908 */
ts4_word ts4d_if_call_seq_XexUnloadImage_82012398(void)
{
    ts4_word p3;
    int t1;

    t1 = XexUnloadImage();
    if ((int)t1 < 0) {
        ts4d_tailcall_fn_8201D840_8201D908((ts4_word)t1);
        p3 = (ts4_word)0;
    } else {
        p3 = (ts4_word)1;
    }
    return p3;
}

/* default.xex 0x82012440: if_call_seq XexLoadImage, ts4d_tailcall_fn_8201D840_8201D908 */
ts4_word ts4d_if_call_seq_XexLoadImage_82012440(ts4_word a0)
{
    ts4_word p4;
    ts4_word loc50[2];
    int t1;
    ts4_word t2;

    t1 = XexLoadImage((ts4_word)a0, (ts4_word)9, (ts4_word)0, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t1 < 0) {
        ts4d_tailcall_fn_8201D840_8201D908((ts4_word)t1);
        p4 = (ts4_word)0;
    } else {
        t2 = loc50[0];
        p4 = (ts4_word)t2;
    }
    return p4;
}

/* default.xex 0x82012538: if_get u32@0x1c, u32@0x8, u64@0x0, u64@0x0 */
ts4_word ts4d_if_get_u32_off1c_82012538(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 28);
    if ((int)(t1 & 0x80) == 0) {
        if ((int)(t1 & 0x40) != 0) {
            t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
            *(ts4_u64 *)((char *)(ts4_word)(a0) + 0) = (ts4_u64)(((t2 + 32767) & 0xffff8000) + (*(ts4_u64 *)((char *)(ts4_word)(a0) + 0)));
        }
    }
    return 0;
}

/* default.xex 0x82012878: if_call_seq u32@0x0, NtWriteFile, u32@0x0, NtWaitForSingleObjectEx */
ts4_word ts4d_if_call_seq_u32_off0_82012878(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word loc50[2];
    ts4_word loc58[2];
    int t2;

    loc50[1] = (ts4_word)(a2 << 12);
    loc50[0] = (ts4_word)0;
    t2 = NtWriteFile((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)(ts4_word)&loc58[0], (ts4_word)a1, (ts4_word)4096, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t2 == 259) {
        NtWaitForSingleObjectEx((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)1, (ts4_word)0, (ts4_word)0);
    }
    return 0;
}

/* default.xex 0x82013540: call_seq lbl_82030DD8, RtlEnterCriticalSection, u32@0xd0, u32@0xd0, RtlLeaveCriticalSection, u32@0x34 */
ts4_word ts4d_call_seq_lbl_82030DD8_82013540(ts4_word a0)
{
    ts4_word t5;

    RtlEnterCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 208) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 208)) | a0);
    RtlLeaveCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    t5 = ts4d_if_call_seq_NtSetEvent_820259C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 52)));
    return t5;
}

/* default.xex 0x820135A0: get u32@-0x4 */
ts4_word ts4d_get_u32_0x4_820135A0(ts4_word a0, ts4_word a1)
{
    (void)a0;
    return ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)(a1) + -4))))((ts4_word)(a1 + -20));
}

/* default.xex 0x820135B0: call_seq lbl_82030DD8, RtlEnterCriticalSection, u32@0x78, u32@0x0, u32@0x4, u32@0x0 */
ts4_word ts4d_call_seq_lbl_82030DD8_820135B0(ts4_word a0)
{
    ts4_word t2;
    ts4_word t6;

    RtlEnterCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    t2 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 120);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)((ts4_word)lbl_82030DD8 + 116);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)t2;
    *(ts4_word *)((char *)(ts4_word)(t2) + 0) = (ts4_word)a0;
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 120) = (ts4_word)a0;
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 208) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 208)) | 1);
    RtlLeaveCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    t6 = ts4d_if_call_seq_NtSetEvent_820259C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 52)));
    return t6;
}

/* default.xex 0x82013D58: loop_call_seq lbl_82001F40, fn_82013CA0, u32@__imp_XexExecutableModuleHandle, u32@0x0, u16@0x2c, u32@__imp_XexExecutableModuleHandle */
ts4_word ts4d_loop_call_seq_lbl_82001F40_82013D58(ts4_word a0)
{
    ts4_word lv8;
    ts4_word p12;
    ts4_word p14;
    ts4_word p16;
    ts4_word loc50[128];
    int t1;
    ts4_word t6;
    unsigned short t7;
    unsigned short t11;
    ts4_word t15;

    t1 = fn_82013CA0((ts4_word)(ts4_word)lbl_82001F40, (ts4_word)12, (ts4_word)a0);
    if ((int)t1 != 0) {
        p16 = (ts4_word)1;
    } else {
        t6 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)__imp_XexExecutableModuleHandle)) + 0);
        t7 = *(unsigned short *)((char *)(ts4_word)(t6) + 44);
        p14 = (ts4_word)t7;
        if ((ts4_word)t7 != 0) {
            lv8 = (ts4_word)0;
            do {
                *(unsigned char *)((char *)(ts4_word)(lv8) + (ts4_word)&loc50[0]) = (unsigned char)(*(unsigned short *)((char *)(ts4_word)((lv8 << 1)) + (*(ts4_word *)((char *)(ts4_word)(t6) + 48))));
                t11 = *(unsigned short *)((char *)(ts4_word)(t6) + 44);
                p12 = (ts4_word)((lv8 + 1) & 0xffff);
                lv8 = p12;
            } while ((ts4_word)p12 < (ts4_word)t11);
            p14 = (ts4_word)t11;
        }
        t15 = fn_82013CA0((ts4_word)(ts4_word)&loc50[0], (ts4_word)p14, (ts4_word)a0);
        p16 = (ts4_word)(t15 != 0);
    }
    return p16;
}

/* default.xex 0x82014380: if_call_seq RtlEnterCriticalSection, u32@-0x4, u16@-0x2, RtlLeaveCriticalSection */
ts4_word ts4d_if_call_seq_RtlEnterCriticalSection_82014380(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word t3;

    p4 = (ts4_word)a0;
    if ((ts4_word)a1 != 0) {
        RtlEnterCriticalSection();
        *(unsigned short *)((char *)(ts4_word)(a1) + -2) = (unsigned short)((*(ts4_word *)((char *)(ts4_word)(a1) + -4)) + 1);
        t3 = RtlLeaveCriticalSection((ts4_word)a0);
        p4 = (ts4_word)t3;
    }
    return p4;
}

/* default.xex 0x820143D8: if_call_seq RtlEnterCriticalSection, u32@-0x4, u16@-0x2, RtlLeaveCriticalSection */
ts4_word ts4d_if_call_seq_RtlEnterCriticalSection_820143D8(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word t3;

    p4 = (ts4_word)a0;
    if ((ts4_word)a1 != 0) {
        RtlEnterCriticalSection();
        *(unsigned short *)((char *)(ts4_word)(a1) + -2) = (unsigned short)(((*(ts4_word *)((char *)(ts4_word)(a1) + -4)) + 65536) + -1);
        t3 = RtlLeaveCriticalSection((ts4_word)a0);
        p4 = (ts4_word)t3;
    }
    return p4;
}

/* default.xex 0x82015048: if_call_seq lbl_82030DD8, u32@0xb4, RtlEnterCriticalSection, u32@0x140, u32@0x140, u32@0x13c */
ts4_word ts4d_if_call_seq_lbl_82030DD8_82015048(ts4_word a0, ts4_word a1)
{
    ts4_word p6;
    int t1;
    ts4_word t3;
    ts4_word t5;

    t1 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 180);
    p6 = (ts4_word)a0;
    if ((int)t1 != 0) {
        RtlEnterCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
        t3 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 320);
        if ((ts4_word)t3 != 0) {
            *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 320) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 316) = (ts4_word)8;
        }
        *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 220) = (ts4_word)a0;
        *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 216) = (ts4_word)a1;
        t5 = RtlLeaveCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* default.xex 0x820196D8: get u32@__imp_KeTimeStampBundle, u32@0x10 */
ts4_word ts4d_get_u32_import_KeTimeStampBundle_820196D8(void)
{
    return (*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)__imp_KeTimeStampBundle)) + 16));
}

/* default.xex 0x82019898: if_call_seq u32@lbl_82030F24, MmAllocatePhysicalMemoryEx, ts4d_tailcall_fn_8201D828_8201D4E8 */
ts4_word ts4d_if_call_seq_u32_lbl_82030F24_82019898(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p2;
    int t1;
    ts4_word t3;

    t1 = *(volatile ts4_word *)lbl_82030F24;
    p2 = (ts4_word)a4;
    if ((int)t1 != 0) {
        p2 = (ts4_word)(a4 & 0xdfffffff);
    }
    t3 = MmAllocatePhysicalMemoryEx((ts4_word)0, (ts4_word)a0, (ts4_word)p2, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    if ((int)t3 == 0) {
        ts4d_tailcall_fn_8201D828_8201D4E8((ts4_word)8);
    }
    return t3;
}

/* default.xex 0x82019908: tailcall MmFreePhysicalMemory */
ts4_word ts4d_tailcall_MmFreePhysicalMemory_82019908(ts4_word a0)
{
    return MmFreePhysicalMemory((ts4_word)0, (ts4_word)a0);
}

/* default.xex 0x82019A98: tailcall fn_8201D878 */
ts4_word ts4d_tailcall_fn_8201D878_82019A98(ts4_word a0)
{
    return fn_8201D878((ts4_word)a0);
}

/* default.xex 0x82019AA0: if_get u32@0x8, ts4d_if_get_u32_off0_82025EC8, u32@0xc, u32@lbl_82030630, u32@0x10, vcall */
ts4_word ts4d_if_get_u32_off8_82019AA0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p7;
    ts4_word loc50[4];
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;

    t1 = *(ts4_word *)((char *)(ts4_word)(a3) + 8);
    t2 = *(ts4_word *)((char *)(ts4_word)(a3) + 12);
    loc50[1] = (ts4_word)t1;
    loc50[0] = (ts4_word)t2;
    t5 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_82030630)) + 16))))((ts4_word)a0, (ts4_word)0, (ts4_word)((ts4_word)ts4d_if_get_u32_off0_82025EC8 | 1), (ts4_word)a4, (ts4_word)a3, (ts4_word)a1, (ts4_word)a2, (ts4_word)(ts4_word)&loc50[0]);
    if ((ts4_word)(t5 & 0xc0000000) == (ts4_word)(3221225472)) {
        ts4d_tailcall_fn_8201D840_8201D908((ts4_word)t5);
        p7 = (ts4_word)0;
    } else {
        p7 = (ts4_word)1;
    }
    return p7;
}

/* default.xex 0x82019C00: if_get u32@lbl_82030630, u32@0x4, vcall, fn_8201D840 */
ts4_word ts4d_if_get_u32_lbl_82030630_82019C00(ts4_word a0)
{
    ts4_word p5;
    int t3;

    t3 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_82030630)) + 4))))((ts4_word)a0);
    if ((int)t3 >= 0) {
        p5 = (ts4_word)1;
    } else {
        fn_8201D840((ts4_word)t3);
        p5 = (ts4_word)0;
    }
    return p5;
}

/* default.xex 0x8201D3E8: get u32@lbl_82033D8C */
ts4_word ts4d_get_u32_lbl_82033D8C_8201D3E8(void)
{
    return (*(ts4_word *)lbl_82033D8C);
}

/* default.xex 0x8201D568: if_call_seq lbl_820305DC, RtlEnterCriticalSection, u32@0x0, u32@0x4, u32@0x0, u32@0x4 */
ts4_word ts4d_if_call_seq_lbl_820305DC_8201D568(ts4_word a0, int a1)
{
    ts4_word t4;
    ts4_word t2;
    ts4_word t3;
    ts4_word t7;

    RtlEnterCriticalSection((ts4_word)(ts4_word)lbl_820305DC);
    if ((int)a1 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_820305F8) + 4);
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_820305F8;
        *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)t4;
        *(ts4_word *)((char *)(ts4_word)(t4) + 0) = (ts4_word)a0;
        *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_820305F8) + 4) = (ts4_word)a0;
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
        *(ts4_word *)((char *)(ts4_word)(t3) + 0) = (ts4_word)t2;
        *(ts4_word *)((char *)(ts4_word)(t2) + 4) = (ts4_word)t3;
    }
    t7 = RtlLeaveCriticalSection((ts4_word)(ts4_word)lbl_820305DC);
    return t7;
}

/* default.xex 0x8201D798: call_seq RtlInitAnsiString, ts4d_get_u16_off0_82026260 */
ts4_word ts4d_call_seq_RtlInitAnsiString_8201D798(ts4_word a0)
{
    ts4_word loc50[2];
    ts4_word t2;

    *(unsigned short *)((char *)loc50 + 0) = (unsigned short)0;
    *(unsigned short *)((char *)loc50 + 2) = (unsigned short)0;
    loc50[1] = (ts4_word)0;
    RtlInitAnsiString((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0);
    t2 = ts4d_get_u16_off0_82026260((ts4_word)(ts4_word)&loc50[0]);
    return t2;
}

/* default.xex 0x8201D818: tailcall fn_82026270 */
ts4_word ts4d_tailcall_fn_82026270_8201D818(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    return fn_82026270((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)-1, (ts4_word)a5);
}

/* default.xex 0x8201D898: if_get u32@lbl_82030630, u32@0x20, vcall, u64@0x0, fn_8201D840 */
ts4_word ts4d_if_get_u32_lbl_82030630_8201D898(ts4_word a0, ts4_word a1)
{
    ts4_word p5;
    ts4_word loc60[16];
    ts4_word loc50[4];
    int t3;

    t3 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_82030630)) + 32))))((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc60[0], (ts4_word)56, (ts4_word)34);
    if ((int)t3 < 0) {
        fn_8201D840((ts4_word)t3);
        p5 = (ts4_word)0;
    } else {
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)*(ts4_u64 *)((char *)loc60 + 40);
        p5 = (ts4_word)1;
    }
    return p5;
}

/* default.xex 0x8201E238: if_call_seq u32@0x18, KeEnterCriticalRegion, RtlEnterCriticalSection, u8@0xcb, u32@0x2c, u8@0xcb */
ts4_word ts4d_if_call_seq_u32_off18_8201E238(ts4_word a0)
{
    ts4_word p8;
    ts4_word p11;
    ts4_word t1;
    unsigned char t4;
    ts4_word t5;
    ts4_word t9;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    KeEnterCriticalRegion();
    RtlEnterCriticalSection((ts4_word)t1);
    t4 = *(unsigned char *)((char *)(ts4_word)(t1) + 203);
    if ((ts4_word)t4 == 0) {
        t5 = *(ts4_word *)((char *)(ts4_word)(t1) + 44);
        *(unsigned char *)((char *)(ts4_word)(t1) + 203) = (unsigned char)1;
        *(ts4_word *)((char *)(ts4_word)(t1) + 136) = (ts4_word)((3221225472) | 622);
        NtClose((ts4_word)t5);
        *(ts4_word *)((char *)(ts4_word)(t1) + 44) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 52) = (ts4_word)0;
        p8 = (ts4_word)0;
    } else {
        p8 = (ts4_word)((3221225472) | 622);
    }
    t9 = RtlLeaveCriticalSection((ts4_word)t1);
    p11 = (ts4_word)t9;
    if ((int)p8 >= 0) {
        t10 = IoDeleteDevice((ts4_word)a0);
        p11 = (ts4_word)t10;
    }
    KeLeaveCriticalRegion((ts4_word)p11);
    return p8;
}

/* default.xex 0x8201E2C0: call_seq lbl_82030F28, u32@0x20, KeSetEvent, u32@lbl_82030F28, KeWaitForSingleObject, u32@lbl_82030F28 */
ts4_word ts4d_call_seq_lbl_82030F28_8201E2C0(void)
{
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F28) + 32) = (ts4_word)1;
    KeSetEvent((ts4_word)((ts4_word)lbl_82030F28 + 16), (ts4_word)1, (ts4_word)0);
    KeWaitForSingleObject((ts4_word)(*(ts4_word *)lbl_82030F28), (ts4_word)3, (ts4_word)1, (ts4_word)0, (ts4_word)0);
    ObDereferenceObject((ts4_word)(*(ts4_word *)lbl_82030F28));
    return 0;
}

/* default.xex 0x8201E328: if_call_seq ExAllocatePoolTypeWithTag, fn_82011ED0, u32@0x10, u8@0x35, u32@0x0, u32@0x4 */
ts4_word ts4d_if_call_seq_ExAllocatePoolTypeWithTag_8201E328(ts4_word a0)
{
    ts4_word t1;

    t1 = ExAllocatePoolTypeWithTag((ts4_word)120, (ts4_word)((1665531904) | 29779), (ts4_word)((a0 == 0) + 1));
    if ((int)t1 != 0) {
        fn_82011ED0((ts4_word)t1, (ts4_word)0, (ts4_word)120);
        *(ts4_word *)((char *)(ts4_word)(t1) + 16) = (ts4_word)1;
        if ((ts4_word)a0 != 0) {
            *(unsigned char *)((char *)(ts4_word)(t1) + 53) = (unsigned char)1;
        }
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)t1;
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)t1;
        *(ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)-1;
        *(ts4_word *)((char *)(ts4_word)(t1) + 40) = (ts4_word)-1;
    }
    return t1;
}

/* default.xex 0x820204A8: if_call_seq u32@0x50, u32@0x18, u32@0xc, ExFreePool, RtlEnterCriticalSection, u32@0x8 */
ts4_word ts4d_if_call_seq_u32_off50_820204A8(ts4_word a0, ts4_word a1)
{
    ts4_word t2;
    ts4_word t3;
    ts4_word t7;
    ts4_word t10;
    ts4_word t11;
    ts4_word t13;

    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 80))) + 24);
    t3 = *(ts4_word *)((char *)(ts4_word)(t2) + 12);
    if ((ts4_word)t3 != 0) {
        ExFreePool((ts4_word)t3);
    }
    RtlEnterCriticalSection((ts4_word)a0);
    t7 = *(ts4_word *)((char *)(ts4_word)(t2) + 8);
    if ((ts4_word)t7 != 0) {
        fn_8201E5E8((ts4_word)t7);
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(t2) + 80);
    t11 = *(ts4_word *)((char *)(ts4_word)(t2) + 84);
    *(ts4_word *)((char *)(ts4_word)(t11) + 0) = (ts4_word)t10;
    *(ts4_word *)((char *)(ts4_word)(t10) + 4) = (ts4_word)t11;
    RtlLeaveCriticalSection((ts4_word)a0);
    *(ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)0;
    t13 = IoCompleteRequest((ts4_word)a1, (ts4_word)1);
    return t13;
}

/* default.xex 0x820205D8: addr lbl_82030F28, fn_8201F380 */
ts4_word ts4d_addr_lbl_82030F28_820205D8(void)
{
    return fn_8201F380((ts4_word)(ts4_word)lbl_82030F28, (ts4_word)1);
}

/* default.xex 0x8202065C: fn  */
void ts4d_fn_8202065C(void)
{
    return;
}

/* default.xex 0x820207D8: if_call_seq RtlEnterCriticalSection, u32@0x88, fn_820203F0, RtlLeaveCriticalSection, u32@0x10, IoCompleteRequest */
ts4_word ts4d_if_call_seq_RtlEnterCriticalSection_820207D8(ts4_word a0, ts4_word a1)
{
    ts4_word p5;
    int t2;
    ts4_word t3;
    ts4_word t7;

    RtlEnterCriticalSection();
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 136);
    if ((int)t2 != 0) {
        p5 = (ts4_word)t2;
    } else {
        t3 = fn_820203F0((ts4_word)a0, (ts4_word)0, (ts4_word)-1);
        p5 = (ts4_word)t3;
    }
    RtlLeaveCriticalSection((ts4_word)a0);
    *(ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)p5;
    t7 = IoCompleteRequest((ts4_word)a1, (ts4_word)1);
    return t7;
}

/* default.xex 0x82022820: if_call_seq fn_82022478, u32@0x0, u32@0x0, u32@0x54, u32@0x54 */
ts4_word ts4d_if_call_seq_fn_82022478_82022820(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    int t1;
    ts4_word t3;

    t1 = fn_82022478((ts4_word)a0, (ts4_word)(a0 + 56), (ts4_word)a1, (ts4_word)0, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    if ((int)t1 >= 0) {
        *(volatile ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)((a1 & 0xfff) + (*(ts4_word *)((char *)(ts4_word)(a4) + 0)));
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 84);
        if ((ts4_word)a1 == (ts4_word)t3) {
            *(volatile ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)(t3 + 4096);
        }
    }
    return t1;
}

/* default.xex 0x82022F18: if_call_seq u32@0x50, u32@0x18, u32@0x8, RtlEnterCriticalSection, IoRemoveShareAccess, u32@0x88 */
ts4_word ts4d_if_call_seq_u32_off50_82022F18(ts4_word a0, ts4_word a1)
{
    ts4_word t2;
    ts4_word t3;
    int t6;
    unsigned char t8;
    int t11;
    unsigned char t12;
    ts4_word t17;
    ts4_word t18;
    ts4_word t26;

    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 80))) + 24);
    t3 = *(ts4_word *)((char *)(ts4_word)(t2) + 8);
    RtlEnterCriticalSection();
    IoRemoveShareAccess((ts4_word)t2, (ts4_word)(t3 + 56));
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 136);
    if ((int)t6 == 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 16)) == 1) {
        t8 = *(unsigned char *)((char *)(ts4_word)(t3) + 53);
        if ((int)(t8 & 0x8) != 0) {
            t11 = fn_82022890((ts4_word)a0, (ts4_word)t3, (ts4_word)1);
            if ((int)t11 >= 0) {
                t12 = *(unsigned char *)((char *)(ts4_word)(t3) + 53);
                if ((int)(t12 & 0x2) == 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 20)) != 0) {
                    fn_82021900((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 32)), (ts4_word)0, (ts4_word)0);
                }
                t17 = *(ts4_word *)((char *)(ts4_word)(t3) + 72);
                t18 = *(ts4_word *)((char *)(ts4_word)(t3) + 76);
                *(volatile ts4_word *)((char *)(ts4_word)(t18) + 0) = (ts4_word)t17;
                *(volatile ts4_word *)((char *)(ts4_word)(t17) + 4) = (ts4_word)t18;
                fn_8201E5E8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 8)));
                *(volatile ts4_word *)((char *)(ts4_word)(t3) + 8) = (ts4_word)0;
            }
        } else {
            if ((int)(t8 & 0x10) != 0) {
                fn_82022890((ts4_word)a0, (ts4_word)t3, (ts4_word)0);
            }
        }
    }
    *(volatile unsigned char *)((char *)(ts4_word)(t2) + 2) = (unsigned char)((*(unsigned char *)((char *)(ts4_word)(t2) + 2)) | 16);
    RtlLeaveCriticalSection((ts4_word)a0);
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)0;
    t26 = IoCompleteRequest((ts4_word)a1, (ts4_word)1);
    return t26;
}

/* default.xex 0x82023E48: if_call_seq u32@0x0, u32@0x4, u32@0x18, u32@0x4, u32@0x18, fn_82022910 */
ts4_word ts4d_if_call_seq_u32_off0_82023E48(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p10;
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word p14;
    int t1;
    ts4_word t4;
    ts4_word t5;
    int t6;
    int t8;
    unsigned char t9;
    unsigned char t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
    if ((int)t1 != 0) {
        p14 = (ts4_word)((3221225472) | 127);
    } else {
        t4 = *(ts4_word *)((char *)(ts4_word)(a2) + 4);
        t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 24);
        if ((ts4_word)t4 != (ts4_word)t5) {
            t6 = fn_82022910((ts4_word)a0, (ts4_word)a1);
            p12 = (ts4_word)t6;
            if ((int)t6 >= 0) {
                if ((ts4_word)t4 > (ts4_word)t5) {
                    t8 = fn_82022B98((ts4_word)a0, (ts4_word)a1, (ts4_word)t4, (ts4_word)1);
                    p10 = (ts4_word)t8;
                    if ((int)t8 >= 0) {
                        t9 = *(unsigned char *)((char *)(ts4_word)(a1) + 53);
                        *(volatile ts4_word *)((char *)(ts4_word)(a1) + 24) = (ts4_word)t4;
                        *(volatile unsigned char *)((char *)(ts4_word)(a1) + 53) = (unsigned char)(t9 | 16);
                        p10 = (ts4_word)0;
                    }
                    p11 = (ts4_word)p10;
                } else {
                    t7 = *(unsigned char *)((char *)(ts4_word)(a1) + 53);
                    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 24) = (ts4_word)t4;
                    *(volatile unsigned char *)((char *)(ts4_word)(a1) + 53) = (unsigned char)(t7 | 16);
                    p11 = (ts4_word)0;
                }
                p12 = (ts4_word)p11;
            }
            p13 = (ts4_word)p12;
        } else {
            p13 = (ts4_word)0;
        }
        p14 = (ts4_word)p13;
    }
    return p14;
}

/* default.xex 0x82024218: if_call_seq u32@0x0, u32@__imp_XexExecutableModuleHandle, u32@0x0, u32@0x58, RtlImageXexHeaderField, u32@0x0 */
ts4_word ts4d_if_call_seq_u32_off0_82024218(ts4_word a0)
{
    ts4_word p7;
    ts4_word t2;
    ts4_word t4;

    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)__imp_XexExecutableModuleHandle)) + 0);
    if ((ts4_word)t2 == 0) {
        p7 = (ts4_word)((3221225472) | 309);
    } else {
        t4 = RtlImageXexHeaderField((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 88)), (ts4_word)((262144) | 6));
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)t4;
        p7 = (ts4_word)((t4 == 0) ? ((3221225472) | 549) : 0);
    }
    return p7;
}

/* default.xex 0x82024D48: if_call_seq u32@lbl_82030F7C, fn_82024CA8, RtlNtStatusToDosError */
ts4_word ts4d_if_call_seq_u32_lbl_82030F7C_82024D48(void)
{
    ts4_word p3;
    int t1;
    ts4_word t2;
    ts4_word t4;

    t1 = *(volatile ts4_word *)lbl_82030F7C;
    if ((int)t1 != 0) {
        t2 = fn_82024CA8();
        p3 = (ts4_word)t2;
    } else {
        p3 = (ts4_word)((3221225472) | 622);
    }
    t4 = RtlNtStatusToDosError((ts4_word)p3);
    return t4;
}

/* default.xex 0x82024D88: if_call_seq lbl_82030F78, u32@0x8, u32@0x4, u32@0x4, fn_82024B18, KeEnterCriticalRegion */
ts4_word ts4d_if_call_seq_lbl_82030F78_82024D88(ts4_word a0)
{
    ts4_word p5;
    ts4_word p16;
    int t1;
    int t7;
    ts4_word t14;
    ts4_word t15;
    int t3;
    ts4_word t4;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F78) + 8);
    if ((int)t1 != 0) {
        KeEnterCriticalRegion();
        t7 = *(volatile ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F78) + 0);
        if ((int)t7 != 0) {
            *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F78) + 0) = (ts4_word)0;
            ExRegisterTitleTerminateNotification((ts4_word)(ts4_word)lbl_820306EC, (ts4_word)0);
        }
        RtlEnterCriticalSection((ts4_word)(ts4_word)lbl_820306B0);
        *(ts4_word *)lbl_82030F90 = (ts4_word)2;
        KeSetEvent((ts4_word)(ts4_word)lbl_820306CC, (ts4_word)1, (ts4_word)0);
        KeWaitForSingleObject((ts4_word)(ts4_word)lbl_820306DC, (ts4_word)3, (ts4_word)1, (ts4_word)0, (ts4_word)0);
        KeResetEvent((ts4_word)(ts4_word)lbl_820306DC);
        t14 = RtlLeaveCriticalSection((ts4_word)(ts4_word)lbl_820306B0);
        t15 = KeLeaveCriticalRegion((ts4_word)t14);
        p16 = (ts4_word)t15;
    } else {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F78) + 4);
        p5 = (ts4_word)a0;
        if ((int)t3 != 0) {
            t4 = fn_82024B18();
            p5 = (ts4_word)t4;
        }
        p16 = (ts4_word)p5;
    }
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030F78) + 4) = (ts4_word)0;
    return p16;
}

/* default.xex 0x82025C10: if_call_seq ts4d_if_get_u32_lbl_82030630_82027A58, ts4d_call_seq_u32_off38_82027BA0, fn_8201D840 */
ts4_word ts4d_if_call_seq_fn_82027A58_82025C10(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word loc50[84];
    ts4_word t1;

    t1 = ts4d_if_get_u32_lbl_82030630_82027A58((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)328);
    if ((int)t1 < 0) {
        fn_8201D840((ts4_word)t1);
        p4 = (ts4_word)0;
    } else {
        ts4d_call_seq_u32_off38_82027BA0((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1);
        p4 = (ts4_word)1;
    }
    return p4;
}

/* default.xex 0x82025C68: if_call_seq RtlInitAnsiString, fn_820278D0, ts4d_call_seq_u32_off38_82027BA0, fn_8201D840 */
ts4_word ts4d_if_call_seq_RtlInitAnsiString_82025C68(ts4_word a0, ts4_word a1)
{
    ts4_word p6;
    ts4_word loc50[2];
    ts4_word loc68[2];
    ts4_word loc58[3];
    ts4_word loc70[84];
    ts4_word t2;
    ts4_word t4;

    loc50[0] = (ts4_word)0;
    RtlInitAnsiString((ts4_word)(ts4_word)&loc68[0], (ts4_word)a0);
    loc58[0] = (ts4_word)-3;
    loc58[2] = (ts4_word)64;
    loc58[1] = (ts4_word)(ts4_word)&loc68[0];
    t2 = fn_820278D0((ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&loc70[0], (ts4_word)328, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t2 < 0) {
        fn_8201D840((ts4_word)t2);
        p6 = (ts4_word)-1;
    } else {
        ts4d_call_seq_u32_off38_82027BA0((ts4_word)(ts4_word)&loc70[0], (ts4_word)a1);
        t4 = loc50[0];
        p6 = (ts4_word)t4;
    }
    return p6;
}

/* default.xex 0x82025DB0: if_get RtlInitAnsiString, u32@lbl_82030630, u32@0x2c, vcall, fn_8201D840, u32@0x0 */
ts4_word ts4d_if_get_RtlInitAnsiString_82025DB0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p9;
    ts4_word loc50[2];
    ts4_word loc58[3];
    ts4_word loc70[16];
    int t4;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;

    (void)a1;
    RtlInitAnsiString((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0);
    loc58[0] = (ts4_word)-3;
    loc58[2] = (ts4_word)64;
    loc58[1] = (ts4_word)(ts4_word)&loc50[0];
    t4 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_82030630)) + 44))))((ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&loc70[0]);
    if ((int)t4 >= 0) {
        t6 = loc70[12];
        t7 = loc70[10];
        t8 = loc70[11];
        *(volatile ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t6;
        *(volatile ts4_u64 *)((char *)(ts4_word)(a2) + 4) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 0);
        *(volatile ts4_u64 *)((char *)(ts4_word)(a2) + 12) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 8);
        *(volatile ts4_u64 *)((char *)(ts4_word)(a2) + 20) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 16);
        *(volatile ts4_word *)((char *)(ts4_word)(a2) + 28) = (ts4_word)t7;
        *(volatile ts4_word *)((char *)(ts4_word)(a2) + 32) = (ts4_word)t8;
        p9 = (ts4_word)1;
    } else {
        fn_8201D840((ts4_word)t4);
        p9 = (ts4_word)0;
    }
    return p9;
}

/* default.xex 0x82025EC8: if_get u32@0x0, u32@0x4, RtlNtStatusToDosError, vcall */
ts4_word ts4d_if_get_u32_off0_82025EC8(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word p5;
    ts4_word t1;
    ts4_word t3;
    ts4_word t2;
    ts4_word t6;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0);
    if ((ts4_word)(t1 & 0xc0000000) == (ts4_word)(3221225472)) {
        t3 = RtlNtStatusToDosError((ts4_word)t1);
        p4 = (ts4_word)t3;
        p5 = (ts4_word)0;
    } else {
        t2 = *(volatile ts4_word *)((char *)(ts4_word)(a1) + 4);
        p4 = (ts4_word)0;
        p5 = (ts4_word)t2;
    }
    t6 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(a0))((ts4_word)p4, (ts4_word)p5, (ts4_word)a1);
    return t6;
}

/* default.xex 0x82025FC8: get u32@__imp_ExLoadedCommandLine */
ts4_word ts4d_get_u32_import_ExLoadedCommandLine_82025FC8(void)
{
    return (*(volatile ts4_word *)__imp_ExLoadedCommandLine);
}

/* default.xex 0x82026208: if_get fn_82026130, u32@__imp_KeDebugMonitorData, u32@0x0, u32@__imp_KeDebugMonitorData, u32@0x0, u32@0x18 */
ts4_word ts4d_if_get_fn_82026130_82026208(void)
{
    ts4_word p10;
    int t1;
    ts4_word t5;
    ts4_word t9;

    t1 = fn_82026130();
    p10 = (ts4_word)t1;
    if ((int)t1 == 0) {
        t5 = *(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)__imp_KeDebugMonitorData)) + 0);
        if ((ts4_word)t5 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)(t5) + 24))))((ts4_word)2, (ts4_word)0);
        }
        t9 = HalReturnToFirmware((ts4_word)1);
        p10 = (ts4_word)t9;
    }
    return p10;
}

/* default.xex 0x82027B48: call_seq RtlInitAnsiString, u32@0x4, u32@0x0, u32@0x8 */
ts4_word ts4d_call_seq_RtlInitAnsiString_82027B48(ts4_word a0, ts4_word a1, ts4_word a2)
{
    RtlInitAnsiString((ts4_word)a1, (ts4_word)a2);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)-4;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)128;
    return a0;
}

/* default.xex 0x82027C60: tailcall fn_82025E60 */
ts4_word ts4d_tailcall_fn_82025E60_82027C60(ts4_word a0, ts4_word a1)
{
    return fn_82025E60((ts4_word)a0, (ts4_word)a1, (ts4_word)0);
}

/* default.xex 0x82027DA0: if_fn  */
ts4_word ts4d_if_fn_82027DA0(ts4_word a0)
{
    if ((int)a0 < 65) {
        return a0;
    }
    if ((int)a0 > 90) {
        return a0;
    }
    return (a0 + 32);
}

/* default.xex 0x820290A0: call_seq u32@0x0, fn_820101A8, u32@0x0, u32@0x4 */
ts4_word ts4d_call_seq_u32_off0_820290A0(ts4_word a0)
{
    ts4_word t2;

    t2 = fn_820101A8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    return t2;
}

/* default.xex 0x820290E0: call_seq ts4d_crt_nh_malloc_82010208, u32@0x0, u32@0x4 */
ts4_word ts4d_call_seq_ts4d_crt_nh_malloc_82010208_820290E0(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    t1 = ts4d_crt_nh_malloc_82010208((ts4_word)a1);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)t1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a1;
    return t1;
}
