/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word MmQueryStatistics();

/* Swing_DLL.xex 0x882DD1B8: loop_set u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x0, u32@0x4 */
ts4_word fn_882DD1B8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word h2;
    ts4_word h1;
    ts4_word lv3;
    ts4_word p5;
    ts4_word p7;
    int p12;
    ts4_word p15;
    ts4_word p17;
    ts4_word t2;
    ts4_word t4;

    (void)a4;
    (void)h2;
    (void)h1;
    h1 = (ts4_word)((char *)(ts4_word)(a2) + 0);
    if (a2) {
        *(ts4_word *)h1 = (ts4_word)0;
    }
    h2 = (ts4_word)((char *)(ts4_word)(a3) + 0);
    if ((ts4_word)a3 != 0) {
        *(ts4_word *)h2 = (ts4_word)0;
    }
    if ((ts4_word)a0 == 0) {
        return ((2289434624) | 2156);
    }
    t2 = *(ts4_word *)(0 + (char *)(ts4_word)(a0));
    if ((ts4_word)(t2 & 0xffffff00) == (ts4_word)((271187968) | 4352)) {
        return 1;
    }
    if ((((((ts4_word)(t2 & 0xffff0000) != (ts4_word)(1180172288) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(1415053312)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(2147352576)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(2147418112)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(4294836224)) && (ts4_word)(t2 & 0xffff0000) != (ts4_word)(4294901760)) {
        return ((2289434624) | 2905);
    }
    lv3 = (ts4_word)(a0 + 4);
    do {
        p15 = (ts4_word)lv3;
        t4 = *(ts4_word *)(0 + (char *)(ts4_word)(lv3));
        if ((int)(t4 & 0x80000000) == 0) {
            if ((ts4_word)(t4 & 0xffff) == 65535) {
                return 1;
            }
            if ((ts4_word)(t4 & 0xffff) == 65534) {
                if ((ts4_word)((t4 >> 16) & 0x7fff) > 1 && (ts4_word)a1 == (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv3) + 4))) {
                    if (a2) {
                        *(ts4_word *)h1 = (ts4_word)(lv3 + 8);
                    }
                    if ((ts4_word)a3 != 0) {
                        *(ts4_word *)h2 = (ts4_word)(((0x7fff & (t4 >> 16)) + -1) << 2);
                    }
                    return 0;
                }
                p12 = (ts4_word)(((0x7fff & (t4 >> 16)) << 2) + lv3);
            } else {
                if ((ts4_word)(t2 & 0xffff) >= 512) {
                    p7 = (ts4_word)((((unsigned int)t4 >> 22) & 0x3c) + lv3);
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

/* Swing_DLL.xex 0x88581AF0: call_seq MmQueryStatistics, u32@0x4, u32@0x0, u32@0x10, u32@0x14, u32@0xc */
void fn_88581AF0(ts4_word a0)
{
    ts4_word t4;
    ts4_word loc50[28];

    loc50[0] = (ts4_word)104;
    MmQueryStatistics((ts4_word)(ts4_word)&loc50[0]);
    *(ts4_word *)(4 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)(16 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
    t4 = loc50[4];
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)((loc50[1]) << 12);
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)((loc50[3]) << 12);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)32;
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(t4 - (loc50[5]));
    return;
}
