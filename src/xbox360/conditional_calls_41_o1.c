/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88001A68[];
extern char lbl_880BD5E0[];
extern char lbl_880BDAD0[];
extern char lbl_880BDB48[];
ts4_word fn_883FF100();
ts4_word fn_885E5BC8();
ts4_word ts4_call_seq_u32_off814_885E1990();
ts4_word ts4_fetch_then_use_float_88317A60(ts4_word, float);
ts4_word ts4_finalize_four_slots_883FFB90();
ts4_word ts4_ring_advance_all_883FFC48();

/* Swing_DLL.xex 0x88400608: if_call_seq fn_883FF100, ts4_ring_advance_all_883FFC48, u8@0x81, u8@0x80, u64@0x90, u64@0x88 */
ts4_word fn_88400608(ts4_word a0)
{
    ts4_word p6;
    int t2;
    float t3;
    ts4_word t5;

    fn_883FF100((ts4_word)(a0 + 20));
    t2 = ts4_ring_advance_all_883FFC48((ts4_word)(a0 + 44));
    p6 = (ts4_word)t2;
    if ((int)t2 == 0) {
        *(volatile unsigned char *)((char *)(ts4_word)(a0) + 129) = (unsigned char)0;
        *(volatile unsigned char *)((char *)(ts4_word)(a0) + 128) = (unsigned char)0;
        *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 144) = (ts4_u64)0;
        *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 136) = (ts4_u64)0;
        t3 = *(float *)lbl_88001A68;
        t5 = ts4_fetch_then_use_float_88317A60((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 16)), t3);
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* Swing_DLL.xex 0x88400670: if_call_seq fn_883FF100, ts4_finalize_four_slots_883FFB90, u8@0x81, u8@0x80, u64@0x90, u64@0x88 */
ts4_word fn_88400670(ts4_word a0)
{
    ts4_word p6;
    int t2;
    float t3;
    ts4_word t5;

    fn_883FF100((ts4_word)(a0 + 20));
    t2 = ts4_finalize_four_slots_883FFB90((ts4_word)(a0 + 44));
    p6 = (ts4_word)t2;
    if ((int)t2 == 0) {
        *(volatile unsigned char *)((char *)(ts4_word)(a0) + 129) = (unsigned char)0;
        *(volatile unsigned char *)((char *)(ts4_word)(a0) + 128) = (unsigned char)0;
        *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 144) = (ts4_u64)0;
        *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 136) = (ts4_u64)0;
        t3 = *(float *)lbl_88001A68;
        t5 = ts4_fetch_then_use_float_88317A60((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 16)), t3);
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* Swing_DLL.xex 0x885E5FB8: call_seq fn_885E5BC8, lbl_880BD5E0, u32@0x10, u32@0x0, u32@0xe4, u32@0xe4 */
ts4_word fn_885E5FB8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;

    (void)a1;
    t1 = fn_885E5BC8((ts4_word)a0, (ts4_word)125, (ts4_word)a2);
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 16) = (ts4_word)1;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_880BD5E0;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 228) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t1) + 228)) | 24);
    ts4_call_seq_u32_off814_885E1990((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 2736)), (ts4_word)t1);
    return a0;
}

/* Swing_DLL.xex 0x885E63A0: call_seq fn_885E5BC8, lbl_880BDAD0, u32@0x10, u32@0x0, u32@0x14, u32@0xe4 */
ts4_word fn_885E63A0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;

    (void)a1;
    t1 = fn_885E5BC8((ts4_word)a0, (ts4_word)136, (ts4_word)a2);
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 16) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_880BDAD0;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 20) = (ts4_word)1;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 228) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t1) + 228)) | 24);
    ts4_call_seq_u32_off814_885E1990((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 2736)), (ts4_word)t1);
    return a0;
}

/* Swing_DLL.xex 0x885E6428: call_seq fn_885E5BC8, lbl_880BDB48, u32@0x10, u32@0x0, u32@0x14, u32@0xe4 */
ts4_word fn_885E6428(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;

    (void)a1;
    t1 = fn_885E5BC8((ts4_word)a0, (ts4_word)135, (ts4_word)a2);
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 16) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_880BDB48;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 20) = (ts4_word)1;
    *(volatile ts4_word *)((char *)(ts4_word)(t1) + 228) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t1) + 228)) | 24);
    ts4_call_seq_u32_off814_885E1990((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 2736)), (ts4_word)t1);
    return a0;
}
