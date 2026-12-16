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
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement, __emit)
#endif

extern char lbl_880B4540[];
extern char lbl_880B4598[];
extern char lbl_880B9788[];
extern char lbl_880B97F0[];
extern char lbl_880B9ED8[];
extern char lbl_880B9F8C[];
extern char lbl_88C42CC8[];
ts4_word KeInsertQueueApc();
ts4_word KeSetEvent();
ts4_word ObDereferenceObject();
ts4_word RtlNtStatusToDosError();
ts4_word fn_885DC838(ts4_word, ts4_word, ...);
ts4_word fn_885DCE58();
ts4_word ts4_get_u32_off1c_885DA1A8();
ts4_word ts4_get_u8_off860_885E1930();
ts4_word ts4_if_call_seq_fn_885A5568_885B6468();
ts4_word ts4_if_call_seq_fn_885A5568_885B64E8();
ts4_word ts4_read_indexed_u32_property_885DCDA8();

/* Swing_DLL.xex 0x883E2E20: loop_get u32@0x54, u32@0x54, u32@0x54, u32@0x18, u32@0x30, u32@0x30 */
ts4_word fn_883E2E20(ts4_word a0)
{
    ts4_word lv3;
    ts4_word lv4;
    ts4_word p6;
    ts4_word p7;
    ts4_word p9;
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 84);
    p9 = (ts4_word)a0;
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(t1) + 84);
        lv3 = (ts4_word)t1;
        lv4 = (ts4_word)t2;
        while ((ts4_word)lv4 != 0) {
            t5 = *(ts4_word *)((char *)(ts4_word)(lv4) + 84);
            p6 = (ts4_word)lv4;
            p7 = (ts4_word)t5;
            lv3 = p6;
            lv4 = p7;
        }
        p9 = (ts4_word)lv3;
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(p9) + 24);
    if ((ts4_word)t10 != 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t10) + 48)) == (ts4_word)p9) {
        *(ts4_word *)((char *)(ts4_word)(t10) + 48) = (ts4_word)0;
    }
    return 0;
}

/* Swing_DLL.xex 0x885B66F0: loop_call_seq u32@0x150, u32@0x0, u32@0x4, ts4_if_call_seq_fn_885A5568_885B64E8, ts4_if_call_seq_fn_885A5568_885B6468 */
ts4_word fn_885B66F0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p5;
    ts4_word p8;
    ts4_word t7;
    ts4_word t6;

    if ((ts4_word)a1 == 0) {
        t7 = ts4_if_call_seq_fn_885A5568_885B6468((ts4_word)(a0 + 132), (ts4_word)a2);
        p8 = (ts4_word)t7;
    } else {
        lv2 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 336));
        while ((ts4_word)lv2 != 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 0)) != (ts4_word)a1) {
            p5 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 4));
            lv2 = p5;
        }
        t6 = ts4_if_call_seq_fn_885A5568_885B64E8((ts4_word)(a0 + 132), (ts4_word)lv2, (ts4_word)a2);
        p8 = (ts4_word)t6;
    }
    return ((p8 == 0) ? ((2147942400) | 14) : 0);
}

/* Swing_DLL.xex 0x885DA4A8: if_get u32@0x0, u32@0x18, u32@0x14, u32@0x4, u32@0x18, RtlNtStatusToDosError */
ts4_word fn_885DA4A8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t8;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)a2;
    *(ts4_word *)((char *)(ts4_word)(t1) + 24) = (ts4_word)0;
    __emit(0x7C0004AC);  /* PowerPC sync barrier. */
    t4 = RtlNtStatusToDosError((ts4_word)a1);
    *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)t4;
    if ((ts4_word)t2 != 0) {
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
        *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
        _InterlockedIncrement((volatile long *)(ts4_word)((t8 + 16)));
        t10 = KeInsertQueueApc((ts4_word)t2, (ts4_word)t1, (ts4_word)0, (ts4_word)0);
        if ((ts4_word)t10 == 0) {
            ts4_get_u32_off1c_885DA1A8((ts4_word)t2);
        }
    } else {
        if ((ts4_word)t3 != 0) {
            *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
            KeSetEvent((ts4_word)t3, (ts4_word)0, (ts4_word)0);
            ObDereferenceObject((ts4_word)t3);
        }
        *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
    }
    return 0;
}

/* Swing_DLL.xex 0x885DEB50: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, fn_885DCE58, lbl_88C42CC8 */
ts4_word fn_885DEB50(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)1877);
    }
    if ((ts4_word)a2 != 0) {
        fn_885DCE58((ts4_word)a2, (ts4_word)24, (ts4_word)a1, (ts4_word)0);
    }
    if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 156)), (ts4_word)39, (ts4_word)a1, (ts4_word)0);
    }
    return 0;
}

/* Swing_DLL.xex 0x885DEBF8: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_read_indexed_u32_property_885DCDA8, ts4_read_indexed_u32_property_885DCDA8 */
ts4_word fn_885DEBF8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p15;
    ts4_word t3;
    ts4_word t4;

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)1932);
    }
    t3 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)20, (ts4_word)a1);
    t4 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)23, (ts4_word)a1);
    if ((ts4_word)t4 == 1 && (ts4_word)t3 == 1) {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)25, (ts4_word)a1, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 176)), (ts4_word)44, (ts4_word)a1, (ts4_word)1);
        }
        p15 = (ts4_word)1;
    } else {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)25, (ts4_word)a1, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 176)), (ts4_word)44, (ts4_word)a1, (ts4_word)0);
        }
        p15 = (ts4_word)0;
    }
    return p15;
}

/* Swing_DLL.xex 0x885DED38: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_read_indexed_u32_property_885DCDA8, ts4_read_indexed_u32_property_885DCDA8 */
ts4_word fn_885DED38(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p15;
    ts4_word t3;
    ts4_word t4;

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)1991);
    }
    t3 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)20, (ts4_word)a1);
    t4 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)21, (ts4_word)a1);
    if ((ts4_word)t4 == 0 && (ts4_word)t3 == 1) {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)26, (ts4_word)a1, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 180)), (ts4_word)45, (ts4_word)a1, (ts4_word)1);
        }
        p15 = (ts4_word)1;
    } else {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)26, (ts4_word)a1, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 180)), (ts4_word)45, (ts4_word)a1, (ts4_word)0);
        }
        p15 = (ts4_word)0;
    }
    return p15;
}

/* Swing_DLL.xex 0x885DFA48: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_read_indexed_u32_property_885DCDA8, fn_885DCE58 */
ts4_word fn_885DFA48(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p14;
    ts4_word t3;

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)2631);
    }
    t3 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)48, (ts4_word)a1);
    if ((ts4_word)t3 <= 1) {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)33, (ts4_word)a1, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 212)), (ts4_word)53, (ts4_word)a1, (ts4_word)0);
        }
        p14 = (ts4_word)0;
    } else {
        if ((ts4_word)a2 != 0) {
            fn_885DCE58((ts4_word)a2, (ts4_word)33, (ts4_word)a1, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 212)), (ts4_word)53, (ts4_word)a1, (ts4_word)1);
        }
        p14 = (ts4_word)1;
    }
    return p14;
}

/* Swing_DLL.xex 0x885DFE20: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_read_indexed_u32_property_885DCDA8, u32@0x4 */
ts4_word fn_885DFE20(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p5;
    ts4_word t3;

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)2877);
    }
    if ((ts4_word)a1 < 16 && (int)a1 != -1) {
        t3 = ts4_read_indexed_u32_property_885DCDA8((ts4_word)a0, (ts4_word)15, (ts4_word)a1);
        p5 = (ts4_word)t3;
    } else {
        p5 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a2) + 4) = (ts4_word)p5;
    *(ts4_word *)((char *)(ts4_word)(a2) + 8) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a2) + 12) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a2) + 16) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a2) + 20) = (ts4_word)7;
    *(ts4_word *)((char *)(ts4_word)(a2) + 24) = (ts4_word)7;
    *(ts4_word *)((char *)(ts4_word)(a2) + 28) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a2) + 32) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a2) + 36) = (ts4_word)1;
    if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 124)), (ts4_word)31, (ts4_word)a1, (ts4_word)p5, (ts4_word)0);
    }
    return 1;
}

/* Swing_DLL.xex 0x885E1EC0: loop_get lbl_880B9ED8, lbl_880B9F8C, lbl_880B4540, fn_885DC838, u32@0x0, u32@0x40 */
ts4_word fn_885E1EC0(ts4_word a0, ts4_word a1)
{
    ts4_word c9;
    ts4_word lv11;
    ts4_word p14;
    ts4_word loc54[1];
    ts4_word loc50[1];
    ts4_word loc58[2];
    ts4_word t1;
    ts4_word t6;
    ts4_word t15;

    t1 = *(ts4_word *)((char *)(ts4_word)(((a1 + 58) << 2)) + a0);
    if ((ts4_word)t1 == 0) {
        fn_885DC838((ts4_word)0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B9F8C, (ts4_word)(ts4_word)lbl_880B9ED8, (ts4_word)2151);
    }
    t6 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 0))) + 64))))((ts4_word)t1);
    if ((int)(t6 & 0xff) != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(t1) + 80)) == 11) {
        loc54[0] = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 944));
        c9 = (ts4_word)4;
        loc50[0] = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((a1 + 32) << 2)) + a0));
        lv11 = (ts4_word)0;
        do {
            *(unsigned char *)((char *)(ts4_word)(lv11) + (ts4_word)&loc58[0]) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)((*(unsigned char *)((char *)(ts4_word)(lv11) + (ts4_word)&loc50[0]))) + (ts4_word)&loc54[0]));
            p14 = (ts4_word)(lv11 + 1);
            lv11 = p14;
        } while (--c9 != 0);
        t15 = loc58[0];
        *(ts4_word *)((char *)(ts4_word)(((a1 + 32) << 2)) + a0) = (ts4_word)t15;
    }
    return t6;
}

/* Swing_DLL.xex 0x885E40E8: loop_get u32@0x30, u32@0x0, u32@0x54, vcall, u32@0x34 */
ts4_word fn_885E40E8(ts4_word a0, ts4_word a1)
{
    ts4_word lv1;
    ts4_word p8;
    unsigned char t2;
    ts4_word t3;

    lv1 = (ts4_word)0;
    do {
        t2 = *(unsigned char *)((char *)(ts4_word)(lv1) + (ts4_word)&a1);
        if ((ts4_word)t2 == 0) {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t3) + 0))) + 84))))((ts4_word)t3, (ts4_word)0, (ts4_word)lv1, (ts4_word)0);
        }
        p8 = (ts4_word)(lv1 + 1);
        lv1 = p8;
    } while ((int)p8 < 4);
    return (*(ts4_word *)((char *)(ts4_word)(a0) + 52));
}

/* Swing_DLL.xex 0x885E4160: loop_get ts4_get_u8_off860_885E1930, u32@0x38, u32@0x0, u32@0x54, vcall, u32@0x3c */
ts4_word fn_885E4160(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p9;
    ts4_word p11;
    ts4_word t1;
    unsigned char t3;
    ts4_word t4;

    t1 = ts4_get_u8_off860_885E1930((ts4_word)a2);
    if ((int)(t1 & 0xff) != 0) {
        lv2 = (ts4_word)0;
        do {
            t3 = *(unsigned char *)((char *)(ts4_word)(lv2) + (ts4_word)&a1);
            if ((ts4_word)t3 == 0) {
                t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
                ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t4) + 0))) + 84))))((ts4_word)t4, (ts4_word)0, (ts4_word)lv2, (ts4_word)0);
            }
            p9 = (ts4_word)(lv2 + 1);
            lv2 = p9;
        } while ((int)p9 < 4);
        p11 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 60));
    } else {
        p11 = (ts4_word)a0;
    }
    return p11;
}
