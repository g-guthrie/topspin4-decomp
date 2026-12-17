/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88D2F130[];
ts4_word fn_88593C30();
ts4_word fn_885D0330();
ts4_word ts4_get_u32_off0_885B8460();
void ts4_pool_free_885B72F0();

/* Swing_DLL.xex 0x883FF718: get u32@0x0, u32@0xc, u32@0x0, vcall, u32@0x4, vcall */
ts4_word fn_883FF718(int a0, ts4_word a1)
{
    ts4_word loc50[2];

    return (((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)(4 + (char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0)))))))((ts4_word)a0, (ts4_word)(((ts4_word (*)(ts4_word))((*(volatile ts4_word *)(12 + (char *)(ts4_word)(((*(ts4_word *)(0 + (char *)(ts4_word)(a1)))))))))((ts4_word)(ts4_word)&loc50[0]))));
}

/* Swing_DLL.xex 0x885B79D8: if_get u32@0xc, u32@0x0, u32@0x8, vcall, u32@0x18, lbl_88D2F130 */
ts4_word fn_885B79D8(int a0, ts4_word a1, int a2)
{
    ts4_word t817;
    ts4_word t717;
    ts4_word t617;
    ts4_word t517;
    ts4_word h2;
    ts4_word h1;
    int p11;
    ts4_word p15;
    ts4_word t1;
    ts4_word t14;
    ts4_word t6;
    int t17;

    h2 = (ts4_word)(12 + (char *)(ts4_word)(a0));
    t1 = *(ts4_word *)h2;
    t717 = (*(ts4_word *)((char *)(ts4_word)(t1) + 0));
    ((ts4_word (*)(ts4_word))(((((*(ts4_word *)(8 + (char *)(ts4_word)((t717)))))))))((ts4_word)t1);
    if (!((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24)) == 0 && (ts4_word)a2 == 0)) {
        t6 = fn_88593C30((ts4_word)(ts4_word)lbl_88D2F130, (ts4_word)20, (ts4_word)((546766848) | 6), (ts4_word)0);
        if ((int)t6 == 0) {
            p11 = (ts4_word)((2147942400) | 14);
        } else {
            *(volatile ts4_word *)((char *)(ts4_word)(t6) + 4) = (ts4_word)a2;
            *(ts4_word *)(0 + (char *)(ts4_word)(t6)) = (ts4_word)(a2 != 0);
            *(volatile ts4_word *)(8 + (char *)(ts4_word)(t6)) = (ts4_word)10;
            *(ts4_word *)(12 + (char *)(ts4_word)(t6)) = (ts4_word)(4 + a0);
            *(volatile ts4_word *)((char *)(ts4_word)(t6) + 16) = (ts4_word)a1;
            h1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20);
            p11 = ts4_get_u32_off0_885B8460((ts4_word)h1, (ts4_word)t6);
            if (0 > (int)p11) {
                ts4_pool_free_885B72F0((ts4_word)t6);
            }

        }
        p15 = (ts4_word)p11;
    } else {
        t617 = (*(volatile ts4_word *)((char *)(ts4_word)(a0) + 148));
        t14 = fn_885D0330((ts4_word)(((t617))), (ts4_word)a1);
        p15 = (ts4_word)t14;
    }
    t17 = *(volatile ts4_word *)h2;
    t817 = (*(ts4_word *)((char *)(ts4_word)(t17) + 0));
    t517 = (*(ts4_word *)(20 + (char *)(ts4_word)(t817)));
    ((ts4_word (*)(ts4_word))((t517)))((ts4_word)t17);
    return p15;
}
