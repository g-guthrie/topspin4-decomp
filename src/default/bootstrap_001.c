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

void ts4d_call_seq_u32_off0_820290A0(ts4_word);
ts4_word ts4d_call_seq_ts4d_crt_nh_malloc_82010208_820290E0(ts4_word, ts4_word);
extern char lbl_82031248[];
ts4_word ts4d_dispatch_once_82016970();
ts4_word ts4d_if_get_u32_off18_82028260();
ts4_word fn_82029128();
ts4_word fn_820291E0();
ts4_word ts4d_if_addr_lbl_82002CA8_82029358();

/* default.xex 0x82029418: if_addr lbl_82031248, fn_820291E0, fn_82029128, ts4d_call_seq_ts4d_crt_nh_malloc_82010208_820290E0, ts4d_call_seq_u32_off0_820290A0, u32@0x2ae8 */
ts4_word ts4d_if_addr_lbl_82031248_82029418(void)
{
    ts4_word t3;
    ts4_word t4;
    ts4_word t6;

    fn_820291E0((ts4_word)(ts4_word)lbl_82031248);
    fn_82029128((ts4_word)(ts4_word)lbl_82031248);
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82031248) + 10984) = (ts4_word)(ts4_word)ts4d_call_seq_ts4d_crt_nh_malloc_82010208_820290E0;
    *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82031248) + 10988) = (ts4_word)(ts4_word)ts4d_call_seq_u32_off0_820290A0;
    t3 = ts4d_if_addr_lbl_82002CA8_82029358((ts4_word)(ts4_word)lbl_82031248);
    if ((ts4_word)(t3 & 0xff) == 0) {
        ts4d_dispatch_once_82016970((ts4_word)t3);
        return -1;
    }
    t4 = ts4d_if_get_u32_off18_82028260((ts4_word)(ts4_word)lbl_82031248);
    if ((ts4_word)(t4 & 0xff) == 0) {
        t6 = ts4d_dispatch_once_82016970((ts4_word)t4);
        ((ts4_word (*)(ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82031248) + 10976))))((ts4_word)t6);
        return -1;
    }
    ts4d_dispatch_once_82016970((ts4_word)t4);
    return 1;
}
