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
/* MSVC 16 has no __lwsync intrinsic. Emit the PowerPC lightweight
 * synchronization barrier before the exchange and before the release. */
void __emit(unsigned int opcode);
#define LIGHTWEIGHT_SYNC() __emit(0x7C2004AC)
extern long _InterlockedExchange(volatile long *value, long v);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedExchange, __emit)
#endif

extern char lbl_820305BC[];
extern char lbl_82030730[];
extern char lbl_82030DD8[];
ts4_word NtWaitForSingleObjectEx();
ts4_word fn_820107E0();
ts4_word fn_820136F0();
ts4_word fn_82014AC0();
ts4_word fn_820150B0();
ts4_word fn_8201C810();
ts4_word fn_8201D840();
ts4_word fn_820240B8();
ts4_word fn_82026328();
ts4_word ts4d_call_seq_lbl_82030DD8_82013540();
ts4_word ts4d_get_u32_import_KeTimeStampBundle_820196D8();
ts4_word ts4d_get_u32_lbl_82033D8C_8201D3E8();
ts4_word ts4d_if_call_seq_fn_820110A0_82010850();
ts4_word ts4d_ms_to_nt_relative_timeout_82027C40();
ts4_word ts4d_tailcall_MmFreePhysicalMemory_82019908();
ts4_word ts4d_tailcall_fn_8201D878_82019A98();

/* default.xex 0x820101A8: if_call_seq ts4d_get_u32_lbl_82033D8C_8201D3E8, fn_8201C810, ts4d_if_call_seq_fn_820110A0_82010850, ts4d_tailcall_fn_8201D878_82019A98, fn_820107E0, u32@0x0 */
void ts4d_crt_free_820101A8(void *a0)
{
    int t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;

    if ((ts4_word)a0 != 0) {
        t2 = fn_8201C810((ts4_word)(ts4d_get_u32_lbl_82033D8C_8201D3E8()), (ts4_word)0, (ts4_word)a0);
        if ((int)t2 == 0) {
            t3 = ts4d_if_call_seq_fn_820110A0_82010850((ts4_word)t2);
            t4 = ts4d_tailcall_fn_8201D878_82019A98((ts4_word)t3);
            t5 = fn_820107E0((ts4_word)t4);
            *(volatile ts4_word *)((char *)(ts4_word)(t3) + 0) = (ts4_word)t5;
        }
    }
    return;
}

/* default.xex 0x820153D8: if_call_seq lbl_82030DD8, u32@0x108, u32@0x100, u32@0x108, u32@0x104, u32@lbl_820305BC */
ts4_word ts4d_acquire_page_entry_820153D8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    ts4_word t120;
    ts4_word p10;
    ts4_word p22;
    ts4_word p23;
    ts4_word p25;
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t20;
    ts4_word t13;

    t1 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 264);
    p25 = (ts4_word)a0;
    h1 = (ts4_word)((ts4_word)lbl_82030DD8 + 256);
    if (1000 > (ts4_word)t1) {
        t2 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 256);
        *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 264) = (ts4_word)(t1 + 1);
        if ((ts4_word)t2 == (ts4_word)h1) {
            t5 = fn_820240B8((ts4_word)4108, (ts4_word)(*(ts4_word *)lbl_820305BC));
            if ((int)t5 != 0) {
                t6 = fn_820136F0((ts4_word)(t5 + 12), (ts4_word)4096, (ts4_word)4, (ts4_word)1);
                *(ts4_word *)((char *)(ts4_word)(t5) + 8) = (ts4_word)t6;
                t7 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 260);
                *(ts4_word *)((char *)(ts4_word)(t5) + 0) = (ts4_word)h1;
                *(ts4_word *)((char *)(ts4_word)(t5) + 4) = (ts4_word)t7;
                *(ts4_word *)((char *)(ts4_word)(t7) + 0) = (ts4_word)t5;
                *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 260) = (ts4_word)t5;
            }
            p10 = (ts4_word)t5;
        } else {
            t120 = (*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 260));
            p10 = (ts4_word)t120;
        }
        t12 = fn_82014AC0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(p10) + 8)), (ts4_word)a1, (ts4_word)a2);
        if (!((ts4_word)t12 == 0)) {
            *(ts4_word *)((char *)(ts4_word)(t12) + 0) = (ts4_word)a0;
            t13 = ts4d_call_seq_lbl_82030DD8_82013540((ts4_word)2);
            p23 = (ts4_word)t13;
        } else {
            t15 = fn_820240B8((ts4_word)4108, (ts4_word)(*(ts4_word *)lbl_820305BC));
            if ((int)t15 != 0) {
                t16 = fn_820136F0((ts4_word)(t15 + 12), (ts4_word)4096, (ts4_word)4, (ts4_word)1);
                *(ts4_word *)((char *)(ts4_word)(t15) + 8) = (ts4_word)t16;
                t17 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 260);
                *(ts4_word *)((char *)(ts4_word)(t15) + 0) = (ts4_word)h1;
                *(ts4_word *)((char *)(ts4_word)(t15) + 4) = (ts4_word)t17;
                *(ts4_word *)((char *)(ts4_word)(t17) + 0) = (ts4_word)t15;
                *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 260) = (ts4_word)t15;
            }
            t20 = fn_82014AC0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t15) + 8)), (ts4_word)a1, (ts4_word)a2);
            p22 = (ts4_word)t20;
            if ((ts4_word)t20 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t20) + 0) = (ts4_word)a0;
                p22 = (ts4_word)(ts4d_call_seq_lbl_82030DD8_82013540((ts4_word)2));
            }
            p23 = (ts4_word)p22;
        }
        p25 = (ts4_word)p23;
    }
    return p25;
}

/* default.xex 0x82016970: if_addr lbl_82030DD8, u32@0xb4, interlocked_xchg, u32@0xb4, fn_820150B0 */
ts4_word ts4d_dispatch_once_82016970(ts4_word a0)
{
    int t1;
    int t2;

    t1 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 180);
    if ((int)t1 != 0) {
        LIGHTWEIGHT_SYNC();
        t2 = _InterlockedExchange((volatile long *)(ts4_word)(((ts4_word)lbl_82030DD8 + 272)), (long)1);
        if ((int)t2 == 0) {
            LIGHTWEIGHT_SYNC();
            *(volatile ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 180) = (ts4_word)t2;
            return fn_820150B0((ts4_word)a0);
        }
        return a0;
    }
    return a0;
}

/* default.xex 0x820241D8: if_tail fn_82026328, ts4d_tailcall_MmFreePhysicalMemory_82019908 */
void ts4d_free_by_memory_type_820241D8(ts4_word a0, ts4_word a1)
{
    if ((int)(a1 & 0x80000000) != 0) {
        if ((ts4_word)a0 == 0) {
            return;
        }
        ts4d_tailcall_MmFreePhysicalMemory_82019908((ts4_word)a0, (ts4_word)a1);
        return;
    }
    fn_82026328((ts4_word)a0, (ts4_word)a1);
    return;
}

/* default.xex 0x82025E60: loop_call_seq ts4d_ms_to_nt_relative_timeout_82027C40, NtWaitForSingleObjectEx, fn_8201D840 */
ts4_word ts4d_wait_single_82025E60(ts4_word a0, ts4_word a1, int a2)
{
    ts4_word lv2;
    ts4_word p5;
    ts4_word loc50[2];
    ts4_word t1;
    int t3;

    t1 = ts4d_ms_to_nt_relative_timeout_82027C40((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1);
    lv2 = (ts4_word)t1;
    do {
        t3 = NtWaitForSingleObjectEx((ts4_word)a0, (ts4_word)1, (ts4_word)(a2 & 0xff), (ts4_word)t1);
        if ((int)t3 < 0) {
            fn_8201D840((ts4_word)t3);
            return -1;
        }
        if ((int)a2 == 0) {
            return t3;
        }
        p5 = (ts4_word)t3;
        lv2 = p5;
    } while ((int)p5 == 257);
    return lv2;
}

/* default.xex 0x82028FF0: if_call_seq ts4d_get_u32_import_KeTimeStampBundle_820196D8, u32@lbl_82030730 */
void ts4d_set_tick_deadline_82028FF0(int a0)
{
    ts4_word p2;
    ts4_word t1;

    if ((int)a0 == -1) {
        p2 = (ts4_word)-1;
    } else {
        t1 = ts4d_get_u32_import_KeTimeStampBundle_820196D8();
        p2 = (ts4_word)(t1 + a0);
    }
    *(volatile ts4_word *)lbl_82030730 = (ts4_word)p2;
    return;
}
