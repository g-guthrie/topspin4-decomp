/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_88594A48();
ts4_word fn_885997A8();
void ts4_if_call_seq_u32_lbl_88D45B38_88884DE0();
ts4_word ts4_loop_call_seq_u32_off4_885A50D0();
void ts4_pool16_clear_885A5E20();
void ts4_pool1_clear_88595070();
void ts4_pool_free_885B72F0();

/* Swing_DLL.xex 0x88595880: loop_call_seq fn_88594A48, ts4_pool_free_885B72F0, fn_88594A48, u32@0xfc, ts4_pool_free_885B72F0, u32@0xfc */
void fn_88595880(ts4_word a0)
{
    ts4_word t1;
    ts4_word t4;
    ts4_word t8;

    while (1) {
        t1 = fn_88594A48((ts4_word)a0);
        if ((ts4_word)t1 == 0) {
            break;
        }
        if ((ts4_word)t1 != 0) {
            ts4_pool_free_885B72F0((ts4_word)t1);
        }
    }
    while (1) {
        t4 = fn_88594A48((ts4_word)(a0 + 124));
        if ((ts4_word)t4 == 0) {
            break;
        }
        if ((ts4_word)t4 != 0) {
            ts4_pool_free_885B72F0((ts4_word)t4);
        }
    }
    t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 252);
    if ((ts4_word)t8 != 0) {
        ts4_if_call_seq_u32_lbl_88D45B38_88884DE0((ts4_word)t8, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 248)));
    }
    ts4_pool1_clear_88595070((ts4_word)(a0 + 124));
    ts4_pool1_clear_88595070((ts4_word)a0);
}

/* Swing_DLL.xex 0x885B85F8: loop_call_seq fn_885997A8, u32@0x8, u32@0x8, ts4_pool_free_885B72F0, ts4_pool16_clear_885A5E20, ts4_loop_call_seq_u32_off4_885A50D0 */
ts4_word fn_885B85F8(ts4_word a0)
{
    ts4_word t1;
    ts4_word t3;
    ts4_word t7;

    while (1) {
        t1 = fn_885997A8((ts4_word)(a0 + 8));
        if ((ts4_word)t1 == 0) {
            break;
        }
        t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
        if ((ts4_word)t3 != 5) {
            ts4_pool_free_885B72F0((ts4_word)t1);
        }
    }
    ts4_pool16_clear_885A5E20((ts4_word)(a0 + 8));
    t7 = ts4_loop_call_seq_u32_off4_885A50D0((ts4_word)a0);
    return t7;
}
