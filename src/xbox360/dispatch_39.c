/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8852DD38();
void fn_88531FF8();
ts4_word fn_888CC2C8();
ts4_word fn_888CC890();
ts4_word fn_888DA850();
ts4_word ts4_gen_select_index_888C2B40();
void ts4_if_addr_lbl_88D4BD24_888C61C0();
ts4_word ts4_loop_call_seq_u32_off20_888DF008();

/* Swing_DLL.xex 0x88454418: if_get u8@0x84, u32@0x8, u32@0x80, fn_8852DD38, u32@0x8, fn_88531FF8 */
ts4_word fn_88454418(ts4_word a0, ts4_word a1)
{
    unsigned char t1;
    ts4_word t2;
    ts4_word t10;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 132);
    if ((ts4_word)t1 != 0) {
        fn_88531FF8((ts4_word)(a0 + 48), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)a1);
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        fn_8852DD38((ts4_word)(a0 + 48), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 128)), (ts4_word)t2, (ts4_word)a1);
    }
    t10 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 0))))((ts4_word)a0, (ts4_word)1);
    return t10;
}

/* Swing_DLL.xex 0x888EE650: if_call_seq u32@0x4c, u32@0x0, ts4_if_addr_lbl_88D4BD24_888C61C0, fn_888CC2C8, fn_888CC890, ts4_loop_call_seq_u32_off20_888DF008 */
void fn_888EE650(ts4_word a0)
{
    ts4_word t2;
    ts4_word t4;
    ts4_word t8;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;
    unsigned char t18;

    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 76))) + 0);
    if ((ts4_word)t2 > 0) {
        t4 = fn_888CC2C8((ts4_word)a0);
        fn_888CC890((ts4_word)t4);
        ts4_loop_call_seq_u32_off20_888DF008((ts4_word)a0);
        fn_888DA850((ts4_word)a0);
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        *(ts4_word *)((char *)(ts4_word)(t8) + 0) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t8) + 0)) + 1);
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 96);
        t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 84);
        *(ts4_word *)((char *)(ts4_word)(t11) + 640) = (ts4_word)(t12 - (*(ts4_word *)((char *)(ts4_word)(t10) + 0)));
        t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 84);
        t16 = *(ts4_word *)((char *)(ts4_word)(t14) + 0);
        if ((ts4_word)t16 >= (ts4_word)t15) {
            t18 = *(unsigned char *)((char *)(ts4_word)(a0) + 314);
            if ((ts4_word)t18 != 0) {
                ts4_gen_select_index_888C2B40((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 88)));
                return;
            }
            ts4_if_addr_lbl_88D4BD24_888C61C0((ts4_word)a0, (ts4_word)0);
            return;
        }
        return;
    }
    ts4_if_addr_lbl_88D4BD24_888C61C0((ts4_word)a0, (ts4_word)0);
    return;
}
