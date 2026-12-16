/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
void __emit(unsigned int opcode);
#ifdef _MSC_VER
#pragma intrinsic(__emit)
#endif

ts4_word ExFreePool();
ts4_word ObDereferenceObject();
ts4_word RtlNtStatusToDosError();
ts4_word fn_8858BE10();
ts4_word fn_8858CA98();
void fn_8858DAA8();
ts4_word fn_8858EE78();
ts4_word fn_8858EF48();
ts4_word fn_8858F0A0();
ts4_word fn_8858F178();
ts4_word fn_8858F640();
ts4_word fn_8858FCA0();
ts4_word ts4_call_seq_fn_8856ABA0_8858FEC8();
ts4_word ts4_call_seq_fn_8858E2E8_8858E698();
ts4_word ts4_call_seq_u32_off868_8858E5C8();
ts4_word ts4_loop_call_seq_fn_88590818_8858E700();
ts4_word ts4_reset_state_by_flags_8858BF48();

/* Swing_DLL.xex 0x8858C0C8: if_call_seq fn_8858BE10, fn_8858CA98, u32@0xc, ts4_reset_state_by_flags_8858BF48 */
void fn_8858C0C8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word loc50[6];
    ts4_word t2;
    ts4_word t4;

    fn_8858BE10((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0);
    t2 = loc50[1];
    fn_8858CA98((ts4_word)a2, (ts4_word)(ts4_word)&a3, (ts4_word)t2, (ts4_word)20, (ts4_word)a1);
    t4 = loc50[0];
    *(ts4_word *)((char *)(ts4_word)(a2) + 12) = (ts4_word)t4;
    if ((int)(a1 & 0x1) != 0) {
        ts4_reset_state_by_flags_8858BF48((ts4_word)a2);
    }
    return;
}

/* Swing_DLL.xex 0x8858CBA0: if_call_seq ts4_call_seq_fn_8856ABA0_8858FEC8, fn_8858FCA0, ts4_call_seq_u32_off868_8858E5C8, fn_8858EF48, u32@0x980, u32@0x97c */
void fn_8858CBA0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p7;
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;

    t1 = ts4_call_seq_fn_8856ABA0_8858FEC8((ts4_word)a0, (ts4_word)0, (ts4_word)0, (ts4_word)a1);
    t2 = fn_8858FCA0((ts4_word)a0, (ts4_word)a2);
    ts4_call_seq_u32_off868_8858E5C8((ts4_word)a0, (ts4_word)1);
    t4 = fn_8858EF48((ts4_word)a0);
    p7 = (ts4_word)t2;
    if ((ts4_word)t4 >= (ts4_word)t1 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 2432)) >= (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 2428))) {
        p7 = (ts4_word)3;
    }
    fn_8858DAA8((ts4_word)a0, (ts4_word)3, (ts4_word)(p7 & 0xff));
    fn_8858DAA8((ts4_word)a0, (ts4_word)8, (ts4_word)((t1 >> 16) & 0xff));
    fn_8858DAA8((ts4_word)a0, (ts4_word)8, (ts4_word)((t1 >> 8) & 0xff));
    fn_8858DAA8((ts4_word)a0, (ts4_word)8, (ts4_word)(t1 & 0xff));
    if ((int)p7 == 1) {
        ts4_call_seq_fn_8858E2E8_8858E698((ts4_word)a0);
        fn_8858F178((ts4_word)a0, (ts4_word)a1);
        fn_8858EE78((ts4_word)a0, (ts4_word)a2);
    } else {
        if ((int)p7 == 2) {
            ts4_loop_call_seq_fn_88590818_8858E700((ts4_word)a0);
            ts4_call_seq_fn_8858E2E8_8858E698((ts4_word)a0);
            fn_8858F640((ts4_word)a0, (ts4_word)a1);
            fn_8858EE78((ts4_word)a0, (ts4_word)a2);
        } else {
            if ((int)p7 == 3) {
                fn_8858EE78((ts4_word)a0, (ts4_word)a2);
                fn_8858F0A0((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 2432)), (ts4_word)t1);
            }
        }
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 2432) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 2432)) + t1);
    return;
}

/* Swing_DLL.xex 0x885DA130: if_call_seq u32@0x0, u32@0x18, u32@0x14, u32@0x4, u32@0x18, RtlNtStatusToDosError */
void fn_885DA130(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(t1) + 24) = (ts4_word)0;
    __emit(0x7C0004AC);
    t4 = RtlNtStatusToDosError((ts4_word)a1);
    *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)t4;
    if ((ts4_word)t2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
        ObDereferenceObject((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 4)));
        ExFreePool((ts4_word)t2);
    } else {
        if ((ts4_word)t3 != 0) {
            *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
            ObDereferenceObject((ts4_word)t3);
        }
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
    return;
}
