/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;

extern char lbl_880418CC[];
extern char lbl_880418D8[];
void fn_8841C678();
ts4_word fn_884DF5A8();
ts4_word fn_8878A150();
ts4_word fn_8878CE98();
ts4_word fn_8878D240();
ts4_word ts4_get_u32_off0_88428980();
ts4_word ts4_get_u32_off0_88428988();
ts4_word ts4_if_call_seq_u32_off4_88428890();
ts4_word ts4_if_set_u32_off0_8862C0E8();
void ts4_loop_call_seq_u8_off620_88781EA8();
ts4_word ts4_tailcall_memcpy_88421450();

/* Swing_DLL.xex 0x88431880: addr lbl_880418D8, ts4_if_call_seq_u32_off4_88428890, lbl_880418CC, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off0_88428988, u32@0x0 */
ts4_word fn_88431880(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word loc50[2];
    ts4_word loc58[2];
    ts4_word t4;
    ts4_word t9;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1, (ts4_word)(ts4_word)lbl_880418D8);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&loc58[0], (ts4_word)a0, (ts4_word)(ts4_word)lbl_880418CC);
    t4 = *(ts4_word *)((char *)(ts4_word)((ts4_get_u32_off0_88428988((ts4_word)(ts4_word)&loc58[0], (ts4_word)0))) + 0);
    *(volatile ts4_word *)(0 + (char *)(ts4_word)((ts4_get_u32_off0_88428988((ts4_word)(ts4_word)&loc50[0], (ts4_word)0)))) = (ts4_word)t4;
    t9 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)(20 + (char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0)))))))((ts4_word)a2, (ts4_word)t4, (ts4_word)(ts4_get_u32_off0_88428980((ts4_word)(ts4_word)&loc50[0])));
    return t9;
}

/* Swing_DLL.xex 0x884DD910: if_call_seq u32@0x4, u32@0x0, u8@0x0, fn_884DF5A8, u32@0x0, u32@0x0 */
ts4_word fn_884DD910(ts4_word a0, ts4_word a1, int a2, ts4_word a3)
{
    ts4_word t416;
    ts4_word h4;
    ts4_word t316;
    ts4_word t216;
    ts4_word h3;
    ts4_u64 t116;
    ts4_word h2;
    ts4_word h1;
    ts4_word loc50[2];
    ts4_word t4;
    ts4_word t1;
    ts4_word t5;
    ts4_word t6;
    ts4_word t9;
    int t10;
    ts4_word t16;

    t1 = *(ts4_word *)(4 + (char *)(ts4_word)(a1));
    h1 = (ts4_word)((char *)(ts4_word)(a1) + 0);
    if ((int)(t1 + -1) == 1 && (ts4_word)(*(unsigned char *)((char *)(ts4_word)((*(ts4_word *)h1)) + 0)) == 0) {
        return 1;
    }
    t4 = fn_884DF5A8((ts4_word)a2, (ts4_word)t1, (ts4_word)16);
    h2 = (ts4_word)((char *)(ts4_word)(a2) + 0);
    t5 = *(ts4_word *)h2;
    t6 = *(ts4_word *)h1;
    ts4_tailcall_memcpy_88421450((ts4_word)((*(ts4_word *)(0 + (char *)(ts4_word)(t5))) + t4), (ts4_word)t6, (ts4_word)t1);
    h3 = (ts4_word)(4 + (char *)(ts4_word)(a3));
    t10 = *(ts4_word *)h3;
    t9 = *(ts4_word *)((char *)(ts4_word)(a3) + 8);
    loc50[0] = (ts4_word)a0;
    loc50[1] = (ts4_word)t4;
    if ((int)t10 == (int)(t9 & 0x3fffffff)) {
        fn_8841C678((ts4_word)a3, (ts4_word)8);
    }
    t116 = (*(ts4_u64 *)((char *)loc50 + 0));
    t216 = (*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    *(ts4_u64 *)(((*(ts4_word *)h3) << 3) + (char *)(ts4_word)(t216)) = (ts4_u64)t116;
    *(ts4_word *)h3 = (ts4_word)((*(ts4_word *)h3) + 1);
    t16 = *(ts4_word *)h2;
    h4 = (ts4_word)((char *)(ts4_word)(t16) + 4);
    t416 = (*(ts4_word *)h4);
    t316 = t416;
    *(ts4_word *)h4 = (ts4_word)(((t316 + t1) + 15) & 0xfffffff0);
    return 0;
}

/* Swing_DLL.xex 0x8878F140: if_set u32@0x1d0, u32@0x1cc, u32@0x1d4, u32@0x0, u32@0x4, ts4_if_set_u32_off0_8862C0E8 */
ts4_word fn_8878F140(ts4_word a0, ts4_args3 sp1, ts4_word a3)
{
    ts4_word loc50[6];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t8;
    ts4_word t9;
    ts4_word t15;
    ts4_word t16;

    t1 = sp1.w[0];
    t2 = sp1.w[2];
    t3 = sp1.w[1];
    *(ts4_word *)(464 + (char *)(ts4_word)(a0)) = (ts4_word)t3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 460) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 468) = (ts4_word)t2;
    t4 = *(ts4_word *)((char *)(ts4_word)(a3) + 0);
    t5 = *(ts4_word *)(4 + (char *)(ts4_word)(a3));
    if ((ts4_word)t4 != (ts4_word)t5) {
        ts4_if_set_u32_off0_8862C0E8((ts4_word)(ts4_word)&loc50[0], (ts4_word)t4);
        t8 = loc50[1];
        t9 = loc50[2];
        *(ts4_word *)(472 + (char *)(ts4_word)(a0)) = (ts4_word)(loc50[0]);
        *(ts4_word *)((char *)(ts4_word)(a0) + 476) = (ts4_word)t8;
        *(ts4_word *)((char *)(ts4_word)(a0) + 480) = (ts4_word)t9;
    }
    t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 436);
    t16 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 0))) + 180);
    return (((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t15) + 0))) + 132))))((ts4_word)t15, (ts4_word)(((ts4_word (*)(ts4_word))(t16))((ts4_word)t1))));
}

/* Swing_DLL.xex 0x887908B0: if_call_seq u32@0xa5c, u32@0x850, u32@0x10, fn_8878A150, fn_8878D240, fn_8878CE98 */
ts4_word fn_887908B0(int a0)
{
    ts4_word t506;
    ts4_word t406;
    ts4_word t306;
    ts4_word t206;
    ts4_word p8;
    ts4_word t106;
    ts4_word t4;
    ts4_word h1;

    t106 = (*(volatile ts4_word *)((char *)(ts4_word)(a0) + 2652));
    t306 = (*(ts4_word *)(2128 + (char *)(ts4_word)(a0)));
    t206 = t306;
    t506 = (*(volatile ts4_word *)((char *)(ts4_word)(a0) + 16));
    t406 = t506;
    h1 = (ts4_word)(a0 + 2664);
    t4 = fn_8878A150((ts4_word)h1, (ts4_word)(t406), (ts4_word)t206, (ts4_word)t106);
    p8 = (ts4_word)t4;
    if ((ts4_word)(t4 & 0xff) != 0) {
        fn_8878D240((ts4_word)a0);
        p8 = (ts4_word)(fn_8878CE98((ts4_word)a0));
        ts4_loop_call_seq_u8_off620_88781EA8((ts4_word)h1);
    }
    return p8;
}
