/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8352F7E8[];
extern char lbl_83531190[];
ts4_word fn_830FFAB0();
ts4_word fn_830FFB68();
ts4_word fn_83109390();
ts4_word fn_83134098();
ts4_word fn_833E3AD0();

/* Loader_DLL.xex 0x83136960: if_call_seq u32@0x4, u32@0x10, u32@0x10, u32@0x0, fn_830FFB68, fn_83134098 */
ts4_word fn_83136960(ts4_word a0, int a1)
{
    ts4_word t851;
    ts4_word t751;
    ts4_word t651;
    ts4_word t551;
    ts4_word t451;
    ts4_word h3;
    ts4_word h2;
    ts4_word t1;
    ts4_word h1;
    int t44;
    ts4_word t49;
    ts4_word t46;
    int t45;
    ts4_word t37;
    short t47;
    int t38;
    ts4_word t14;
    int t33;
    ts4_word t15;
    ts4_word t21;
    ts4_word t22;
    ts4_word t17;
    ts4_word t2;
    int t6;

    (void)t47;
    (void)t33;
    (void)t6;
    h2 = (ts4_word)(0 + (char *)(ts4_word)(a0));
    t1 = *(ts4_word *)(4 + (char *)(ts4_word)(a1));
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 4);
    h3 = (ts4_word)((char *)(ts4_word)(a1) + 16);
    if (t1) {
        if (10 != (ts4_word)t1) {
            if ((ts4_word)t1 != 14) {
                if (((ts4_word)t1 != 2012 && (ts4_word)t1 != 2015) && (ts4_word)t1 != 2017) {
                    if (2022 == (ts4_word)t1) {
                        t851 = (*(volatile ts4_word *)h3);
                        t451 = t851;
                        t44 = *(ts4_word *)((char *)(ts4_word)((t451)) + 0);
                        if (!((int)t44 != 4)) {
                            t45 = *(ts4_word *)h1;
                            if ((ts4_word)t45 != 0) {
                                t46 = fn_830FFB68((ts4_word)t45);
                                t47 = fn_83109390((ts4_word)t46, (ts4_word)a1);
                            }
                        } else {
                            if ((int)t44 == 5) {
                                t49 = *(ts4_word *)h1;
                                if (t49) {
                                    fn_83109390((ts4_word)(fn_830FFB68((ts4_word)t49)), (ts4_word)a1);
                                }
                            }
                        }
                    }
                } else {
                    t37 = *(ts4_word *)h1;
                    if (0 != (ts4_word)t37) {
                        t38 = fn_830FFB68((ts4_word)t37);
                        fn_83109390((ts4_word)t38, (ts4_word)a1);
                    }
                }
            } else {
                t14 = *(ts4_word *)h3;
                t15 = *(ts4_word *)(0 + (char *)(ts4_word)(t14));
                if ((ts4_word)t15 == 1) {
                    if ((ts4_word)(*(ts4_word *)h1) != 0) {
                        if ((fn_830FFAB0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t14) + 4)), (ts4_word)(*(ts4_word *)lbl_8352F7E8)))) {
                            t751 = (*(ts4_word *)h1);
                            t651 = t751;
                            t551 = t651;
                            t33 = fn_83109390((ts4_word)(fn_830FFB68((ts4_word)t551)), (ts4_word)a1);
                        }
                    }
                } else {
                    if (4 != (ts4_word)t15) {
                        if ((ts4_word)t15 == 3) {
                            t21 = *(ts4_word *)h1;
                            if (t21) {
                                t22 = fn_830FFB68((ts4_word)t21);
                                fn_83109390((ts4_word)t22, (ts4_word)a1);
                            }
                        }
                    } else {
                        t17 = *(ts4_word *)h1;
                        if (t17) {
                            fn_83109390((ts4_word)(fn_830FFB68((ts4_word)t17)), (ts4_word)a1);
                        }
                    }
                }
            }
        } else {
            fn_83134098((ts4_word)(fn_830FFB68((ts4_word)(*(ts4_word *)h2))), (ts4_word)0, (ts4_word)0);
        }
    } else {
        t2 = *(ts4_word *)h3;
        if ((int)((*(ts4_word *)(16 + (char *)(ts4_word)(t2))) & 0x1) == 0) {
            t6 = fn_83134098((ts4_word)(fn_830FFB68((ts4_word)(((*(ts4_word *)h2))))), (ts4_word)1, (ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x831430C8: if_get u32@lbl_83531190, u32@0x0, u32@0x30, vcall, u32@lbl_83531190, u32@0x0 */
ts4_word fn_831430C8(void)
{
    ts4_word t108;
    ts4_word t1;
    unsigned short t8;
    ts4_word t5;

    (void)t8;
    t1 = *(volatile ts4_word *)lbl_83531190;
    if (0 != (ts4_word)t1) {
        ((ts4_word (*)(ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(ts4_word *)(0 + (char *)(ts4_word)(t1)))) + 48))))((ts4_word)t1);
        t5 = *(ts4_word *)lbl_83531190;
        t108 = (*(volatile ts4_word *)((char *)(ts4_word)(((*(ts4_word *)((char *)(ts4_word)(t5) + 0)))) + 8));
        t8 = ((ts4_word (*)(ts4_word))(t108))((ts4_word)t5);
        *(ts4_word *)lbl_83531190 = (ts4_word)0;
    }
    return 0;
}

/* Loader_DLL.xex 0x8314C6F0: loop_get fn_833E3AD0, u32@0x14c, u32@0x0, u32@0x88, vcall, u32@0x18c */
ts4_word fn_8314C6F0(ts4_word a0, ts4_word a1)
{
    ts4_word lv2;
    ts4_word lv3;
    ts4_word p8;
    int p9;
    ts4_word p10;
    ts4_word p12;
    ts4_word t4;
    ts4_word t13;

    if (0 == (ts4_word)a1) {
        p10 = (ts4_word)0;
        p12 = (ts4_word)0;
    } else {
        fn_833E3AD0((ts4_word)(400 + a0), (ts4_word)a1, (ts4_word)64);
        lv2 = (ts4_word)0;
        lv3 = (ts4_word)(400 + a0);
        do {
            t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)(0 + (char *)(ts4_word)(t4)))) + 136))))((ts4_word)t4, (ts4_word)lv2, (ts4_word)lv3);
            p8 = (ts4_word)(1 + lv2);
            p9 = (ts4_word)(lv3 + 16);
            lv2 = p8;
            lv3 = p9;
        } while ((ts4_word)p8 < 4);
        p10 = (ts4_word)15;
        p12 = (ts4_word)15;
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 396) = (ts4_word)p10;
    t13 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 332);
    return (((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)(48 + (char *)(ts4_word)((*(ts4_word *)(0 + (char *)(ts4_word)(t13))))))))((ts4_word)t13, (ts4_word)172, (ts4_word)p12));
}

/* Loader_DLL.xex 0x834774E0: get  */
void fn_834774E0(int a0, ts4_word a1)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile float *)(0 + (char *)(ts4_word)(a0));
    *(float *)(0 + (char *)(ts4_word)(a0)) = (t2 + t1);
    t3 = *(float *)((char *)(ts4_word)(a0) + 4);
    t5 = *(float *)((char *)(ts4_word)(a0) + 8);
    t4 = *(float *)((char *)(ts4_word)(a1) + 4);
    *(float *)(4 + (char *)(ts4_word)(a0)) = (t4 + t3);
    t7 = *(float *)((char *)(ts4_word)(a0) + 12);
    t6 = *(float *)((char *)(ts4_word)(a1) + 8);
    *(float *)((char *)(ts4_word)(a0) + 8) = (t6 + t5);
    *(float *)((char *)(ts4_word)(a0) + 12) = (t7 + (*(float *)((char *)(ts4_word)(a1) + 12)));
    return;
}
