/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_830FFB68();
ts4_word fn_83127A18();
ts4_word fn_83127B28();
ts4_word ts4l_call_seq_fn_83123920_83124890();
ts4_word ts4l_if_get_u32_lbl_83527D98_831115D0();

/* Loader_DLL.xex 0x83127C10: if_call_seq u32@0x4, u32@0x10, u8@0xc, ts4l_if_get_u32_lbl_83527D98_831115D0, u32@0x0, u32@0x4 */
ts4_word fn_83127C10(ts4_word a0, int a1)
{
    ts4_word t116;
    ts4_word h2;
    ts4_word h1;
    int t1;
    ts4_word t11;
    ts4_word t13;
    ts4_word t14;
    ts4_word t4;
    ts4_word t5;

    (void)h1;
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    h1 = (ts4_word)((char *)(ts4_word)(a1) + 8);
    h2 = (ts4_word)((char *)(ts4_word)(a1) + 16);
    if ((ts4_word)t1 != 36) {
        if (2006 == (ts4_word)t1) {
            t11 = *(ts4_word *)h2;
            *(ts4_word *)h1 = (ts4_word)1;
            t13 = fn_830FFB68((ts4_word)(*(ts4_word *)(0 + (char *)(ts4_word)(a0))));
            t14 = ts4l_call_seq_fn_83123920_83124890((ts4_word)t13);
            t116 = (*(ts4_word *)(0 + (char *)(ts4_word)(a0)));
            fn_83127B28((ts4_word)t116, (ts4_word)t11, (ts4_word)t14);
        }
    } else {
        t4 = ts4l_if_get_u32_lbl_83527D98_831115D0((ts4_word)(*(unsigned char *)((char *)(ts4_word)((*(ts4_word *)h2)) + 12)));
        t5 = *(ts4_word *)((char *)(ts4_word)(t4) + 0);
        if ((ts4_word)t5 != 0) {
            *(ts4_word *)h1 = (ts4_word)1;
        } else {
            fn_83127A18((ts4_word)(fn_830FFB68((ts4_word)(*(ts4_word *)(0 + (char *)(ts4_word)(a0))))), (ts4_word)a1, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x8343F160: loop_set u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x4 */
ts4_word fn_8343F160(ts4_word a0, ts4_word a1, ts4_word a2, int a3, int a4)
{
    ts4_word h2;
    ts4_word h1;
    ts4_word lv3;
    ts4_word p5;
    ts4_word p7;
    int p12;
    ts4_word p17;
    ts4_word t2;
    ts4_word p15;
    ts4_word t4;

    (void)a4;
    (void)h2;
    (void)h1;
    h2 = (ts4_word)(0 + (char *)(ts4_word)(a2));
    if ((ts4_word)a2 != 0) {
        *(ts4_word *)h2 = (ts4_word)0;
    }
    h1 = (ts4_word)((char *)(ts4_word)(a3) + 0);
    if ((ts4_word)a3 != 0) {
        *(ts4_word *)h1 = (ts4_word)0;
    }
    if ((ts4_word)a0 == 0) {
        return (2156 | (2289434624));
    }
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_word)(t2 & 0xffffff00) == (ts4_word)((271187968) | 4352)) {
        return 1;
    }
    if ((((((ts4_word)(t2 & 0xffff0000) != (ts4_word)(1180172288) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(1415053312)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(2147352576)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(2147418112)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(4294836224)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(4294901760)) {
        return ((2289434624) | 2905);
    }
    lv3 = (ts4_word)(a0 + 4);
    do {
        t4 = *(ts4_word *)((char *)(ts4_word)(lv3) + 0);
        p15 = (ts4_word)lv3;
        if ((int)(t4 & 0x80000000) == 0) {
            if ((ts4_word)(0xffff & t4) == 65535) {
                return 1;
            }
            if ((ts4_word)(t4 & 0xffff) == 65534) {
                if ((ts4_word)((t4 >> 16) & 0x7fff) > 1 && (ts4_word)a1 == (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv3) + 4))) {
                    if ((ts4_word)a2 != 0) {
                        *(ts4_word *)h2 = (ts4_word)(lv3 + 8);
                    }
                    if ((ts4_word)a3 != 0) {
                        *(volatile ts4_word *)h1 = (ts4_word)((((t4 >> 16) & 0x7fff) + -1) << 2);
                    }
                    return 0;
                }
                p12 = (ts4_word)((((t4 >> 16) & 0x7fff) << 2) + lv3);
            } else {
                if ((ts4_word)(0xffff & t2) >= 512) {
                    p7 = (ts4_word)(lv3 + (0x3c & ((unsigned int)t4 >> 22)));
                } else {
                    p5 = (ts4_word)lv3;
                    if ((ts4_word)(t4 & 0xffff) == 81) {
                        p5 = (ts4_word)(lv3 + 20);
                    }
                    p7 = (ts4_word)p5;
                }
                p12 = (ts4_word)p7;
            }
            p15 = (ts4_word)p12;
        }
        p17 = (ts4_word)(p15 + 4);
        lv3 = p17;
    } while (1);
}
