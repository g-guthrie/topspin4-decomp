/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_88322AB0();
ts4_word fn_8832EAA8();
ts4_word fn_8832EBE0();
ts4_word ts4_call_seq_fn_8831A830_88322A78();
ts4_word ts4_call_seq_fn_8857AFE8_8831A8F0();
ts4_word ts4_if_get_u32_off238_8832C2E8();

/* Swing_DLL.xex 0x88425670: get  */
void fn_88425670(ts4_word a0, ts4_word a1)
{
    float t4;

    *(float *)((char *)(ts4_word)(a0) + 0) = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(float *)((char *)(ts4_word)(a0) + 20) = (*(float *)((char *)(ts4_word)(a1) + 20));
    *(float *)((char *)(ts4_word)(a0) + 40) = (*(float *)((char *)(ts4_word)(a1) + 40));
    t4 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 12) = t4;
    *(float *)((char *)(ts4_word)(a0) + 28) = t4;
    *(float *)((char *)(ts4_word)(a0) + 44) = t4;
    *(float *)((char *)(ts4_word)(a0) + 4) = (*(float *)((char *)(ts4_word)(a1) + 16));
    *(float *)((char *)(ts4_word)(a0) + 16) = (*(float *)((char *)(ts4_word)(a1) + 4));
    *(float *)((char *)(ts4_word)(a0) + 8) = (*(float *)((char *)(ts4_word)(a1) + 32));
    *(float *)((char *)(ts4_word)(a0) + 32) = (*(float *)((char *)(ts4_word)(a1) + 8));
    *(float *)((char *)(ts4_word)(a0) + 24) = (*(float *)((char *)(ts4_word)(a1) + 36));
    *(float *)((char *)(ts4_word)(a0) + 36) = (*(float *)((char *)(ts4_word)(a1) + 24));
    return;
}
