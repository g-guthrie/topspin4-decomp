/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Loader_DLL.xex, Xbox 360,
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

extern char lbl_83002880[];
extern char lbl_83002888[];
extern char lbl_83027608[];
extern char lbl_83038460[];
extern char lbl_83544EBC[];
extern char lbl_83544EC0[];
extern char lbl_83544EC4[];
extern char lbl_83544EC8[];
ts4_word fn_830B9C30();
ts4_word fn_830BEA38();
ts4_word fn_831D5138();
ts4_word fn_832FA6A0();
ts4_word fn_83350E18();
double fn_833E10B0(double, float);
ts4_word fn_8340BCE8();
ts4_word fn_8340C4F8();
ts4_word fn_8348A410();
ts4_word fn_8348C680();
ts4_word fn_834CDEC8();
ts4_word fn_834E9458();
ts4_word fn_834E9578();
ts4_word fn_83514B48();
ts4_word ts4_call_seq_fn_830FA9F8_830F7A08();
ts4_word ts4_fn_8348AD98();
ts4_word ts4_tailcall_NetDll_XNetCleanup_830F7600();
ts4_word ts4_tailcall_fn_833E1758_833E0E88();
ts4_word ts4l_bitw_put_831D50A0();
ts4_word ts4l_blit_planes_83318EA8();
ts4_word ts4l_holder_free_8348CDB8();
ts4_word ts4l_if_atomic_interlocked_dec_830AF1B8();
ts4_word ts4l_if_get_u32__imp_KeCertMonitorData_830AAC58();
ts4_word ts4l_vec20_erase_830A2318();
ts4_word ts4l_vector_words5_insert_n_830A3290();

/* Loader_DLL.xex 0x830A1C78: if_call_seq u32@0x0, u32@0x4, u32@0x4, ts4l_vector_words5_insert_n_830A3290, ts4l_vec20_erase_830A2318 */
ts4_word ts4l_if_call_seq_u32_off0_830A1C78(ts4_word a0, ts4_word a1)
{
    ts4_word loc50[6];
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
    loc50[0] = (ts4_word)0;
    loc50[1] = (ts4_word)0;
    loc50[2] = (ts4_word)-1;
    loc50[3] = (ts4_word)0;
    *(unsigned char *)((char *)loc50 + 16) = (unsigned char)0;
    if ((ts4_word)a1 < (ts4_word)((int)(t2 - t1) / (int)20)) {
        t5 = ts4l_vec20_erase_830A2318((ts4_word)a0, (ts4_word)(((a1 + (a1 << 2)) << 2) + t1), (ts4_word)t2);
        return t5;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    return (ts4l_vector_words5_insert_n_830A3290((ts4_word)a0, (ts4_word)t3, (ts4_word)(a1 - ((int)(t3 - t1) / (int)20)), (ts4_word)(ts4_word)&loc50[0]));
}

/* Loader_DLL.xex 0x830C01A0: if_call_seq u32@0x350c, u32@0x3510, u32@0x350c, u32@0x3510, fn_830B9C30, u32@0x0 */
ts4_word ts4l_if_call_seq_u32_off350c_830C01A0(ts4_word a0, int a1)
{
    ts4_word p6;
    ts4_word p7;
    ts4_word p9;
    ts4_word t8;
    ts4_word t3;
    ts4_word t4;
    int t5;

    if ((ts4_word)a1 == 0) {
        t8 = fn_830BEA38((ts4_word)a0);
        p9 = (ts4_word)t8;
    } else {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 13580);
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 13584);
        p6 = (ts4_word)t3;
        p7 = (ts4_word)(a0 + 13568);
        if ((ts4_word)(t3 + 8) > (ts4_word)t4) {
            t5 = fn_830B9C30((ts4_word)(a0 + 13568));
            p6 = (ts4_word)t5;
            p7 = (ts4_word)t5;
        }
        *(volatile ts4_word *)((char *)(ts4_word)(p6) + 0) = (ts4_word)(2365587456);
        *(volatile ts4_word *)(4 + (char *)(ts4_word)(p6)) = (ts4_word)a1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 13580) = (ts4_word)(p6 + 8);
        *(volatile ts4_word *)(11984 + (char *)(ts4_word)(a0)) = (ts4_word)0;
        p9 = (ts4_word)p7;
    }
    return p9;
}

/* Loader_DLL.xex 0x831B05F8: get u32@0x8 */
void ts4l_get_u32_off8_831B05F8(ts4_word a0, float f1)
{
    ts4_word t1;
    float t2;
    float t4;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    t2 = *(volatile float *)((char *)(ts4_word)(a0) + 12);
    t4 = *(float *)(a0 + (char *)(ts4_word)((t1 << 2)));
    *(float *)((char *)(ts4_word)(a0) + 4) = (*(float *)((char *)(ts4_word)(a0) + 0));
    *(float *)((char *)(ts4_word)(a0) + 0) = f1;
    *(float *)((char *)(ts4_word)(a0) + 16) = ((t4 * t2) + f1);
    return;
}

/* Loader_DLL.xex 0x831BD3C0: set u16@0x0, u8@0x2 */
void ts4l_set_u16_off0_831BD3C0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word locm10[1];
    unsigned char t1;

    (void)a2;
    locm10[0] = (ts4_word)(a0 << 4);
    t1 = *(unsigned char *)((char *)locm10 + 2);
    h1 = (ts4_word)(((a3 + (a3 << 1)) + a1));
    *(unsigned short *)((char *)(ts4_word)h1 + 0) = (unsigned short)(*(unsigned short *)((char *)locm10 + 0));
    *(unsigned char *)((char *)(ts4_word)h1 + 2) = (unsigned char)t1;
    return;
}

/* Loader_DLL.xex 0x831BF658: if_call_seq fn_833E10B0, lbl_83027608 */
float ts4l_if_call_seq_fn_833E10B0_831BF658(ts4_word a0)
{
    double t303;
    double t203;
    double t103;

    if (!((int)a0 >= 0 && (int)a0 < 192)) {
        t303 = (*(double *)lbl_83002880);
        t203 = t303;
        t103 = (t203);
        return ((float)(fn_833E10B0(t103, (((float)((double)((ts4_s64)(int)a0))) * (*(float *)lbl_83002888)))));
    }
    return (*(float *)((ts4_word)lbl_83027608 + (char *)(ts4_word)((a0 << 2))));
}

/* Loader_DLL.xex 0x831D55B8: if_call_seq u32@0x10, ts4l_bitw_put_831D50A0, ts4l_bitw_put_831D50A0, fn_831D5138 */
ts4_word ts4l_if_call_seq_u32_off10_831D55B8(ts4_word a0)
{
    ts4_word p4;
    ts4_word p3;
    ts4_word t1;
    ts4_word p5;
    ts4_word t2;
    int t6;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    if ((int)(0x7 & t1) != 0) {
        t2 = ts4l_bitw_put_831D50A0((ts4_word)a0, (ts4_word)0, (ts4_word)1);
        p3 = (ts4_word)t2;
        p5 = (ts4_word)((t1 & 0x7) + -1);
        p4 = (ts4_word)255;
    } else {
        p3 = (ts4_word)a0;
        p5 = (ts4_word)8;
        p4 = (ts4_word)127;
    }
    t6 = ts4l_bitw_put_831D50A0((ts4_word)p3, (ts4_word)p4, (ts4_word)p5);
    t7 = fn_831D5138((ts4_word)t6);
    return t7;
}

/* Loader_DLL.xex 0x832548F8: set u16@0x0, u8@0x2 */
void ts4l_set_u16_off0_832548F8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word locm10[1];
    unsigned char t1;

    (void)a2;
    locm10[0] = (ts4_word)(a0 << 4);
    t1 = *(unsigned char *)((char *)locm10 + 2);
    h1 = (ts4_word)(((a3 + (a3 << 1)) + a1));
    *(unsigned short *)((char *)(ts4_word)h1 + 0) = (unsigned short)(*(unsigned short *)((char *)locm10 + 0));
    *(unsigned char *)((char *)(ts4_word)h1 + 2) = (unsigned char)t1;
    return;
}

/* Loader_DLL.xex 0x83256750: if_call_seq fn_833E10B0, lbl_83038460 */
float ts4l_if_call_seq_fn_833E10B0_83256750(int a0)
{
    double t103;
    double t3;

    if (!((int)a0 >= 0 && (int)a0 < 192)) {
        t103 = (*(double *)lbl_83002880);
        t3 = fn_833E10B0(t103, (((float)((double)((ts4_s64)(int)a0))) * (*(float *)lbl_83002888)));
        return ((float)t3);
    }
    return (*(float *)((char *)(ts4_word)((a0 << 2)) + (ts4_word)lbl_83038460));
}

/* Loader_DLL.xex 0x8326DCC0: set u16@0x0, u8@0x2 */
void ts4l_set_u16_off0_8326DCC0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    ts4_word locm10[1];
    unsigned char t1;

    locm10[0] = (ts4_word)(a0 << 4);
    t1 = *(unsigned char *)((char *)locm10 + 2);
    h1 = (ts4_word)(((a2 + (a2 << 1)) + a1));
    *(unsigned short *)((char *)(ts4_word)h1 + 0) = (unsigned short)(*(unsigned short *)((char *)locm10 + 0));
    *(unsigned char *)((char *)(ts4_word)h1 + 2) = (unsigned char)t1;
    return;
}

/* Loader_DLL.xex 0x83275210: if_call_seq u32@0x4ffc, fn_8340BCE8, u64@0x4fe8, u64@0x4ff0, u32@0x4ffc, u64@0x4ff0 */
void ts4l_if_call_seq_u32_off4ffc_83275210(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_u64 t104;
    ts4_word loc50[4];
    ts4_u64 t3;
    ts4_u64 t4;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 20476)) != 0) {
        fn_8340BCE8((ts4_word)(ts4_word)&loc50[0]);
        t3 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 20456);
        t4 = *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 20464);
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20464) = (ts4_u64)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 20476) = (ts4_word)0;
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20456) = (ts4_u64)(t3 + (*(ts4_u64 *)((char *)loc50 + 0)));
        t104 = (*(ts4_u64 *)((char *)loc50 + 0));
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448) = (ts4_u64)(((*(ts4_u64 *)((char *)(ts4_word)(a0) + 20448)) - t104) + t4);
    }
    return;
}

/* Loader_DLL.xex 0x8329F9A8: if_call_seq u32@0x4ffc, fn_8340BCE8, u64@0x4fe8, u64@0x4ff0, u32@0x4ffc, u64@0x4ff0 */
void ts4l_if_call_seq_u32_off4ffc_8329F9A8(ts4_word a0, ts4_word a1, ts4_word a2, int a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word loc50[4];
    ts4_u64 t3;
    ts4_u64 t4;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 20476)) != 0) {
        fn_8340BCE8((ts4_word)(ts4_word)&loc50[0]);
        t4 = *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 20464);
        t3 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 20456);
        *(ts4_word *)((char *)(ts4_word)(a0) + 20476) = (ts4_word)0;
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20456) = (ts4_u64)(t3 + (*(ts4_u64 *)((char *)loc50 + 0)));
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448) = (ts4_u64)(((*(ts4_u64 *)((char *)(ts4_word)(a0) + 20448)) - (*(ts4_u64 *)((char *)loc50 + 0))) + t4);
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20464) = (ts4_u64)0;
    }
    return;
}

/* Loader_DLL.xex 0x832A1860: if_call_seq u16@0x34, fn_83514B48, u32@0xf6c, u32@0x50d0, ts4l_blit_planes_83318EA8 */
ts4_word ts4l_if_call_seq_u16_off34_832A1860(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word p7;
    ts4_word t2;
    int t3;

    h1 = (ts4_word)(a0 + 15984);
    if ((int)h1 != 0) {
        t2 = fn_83514B48((ts4_word)a0, (ts4_word)h1, (ts4_word)a1, (ts4_word)0, (ts4_word)0, (ts4_word)(((*(unsigned short *)((char *)(ts4_word)(h1) + 52))) >> 1));
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 3948);
        if ((int)t3 == 0) {
            ts4l_blit_planes_83318EA8((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20688)));
        }
        p7 = (ts4_word)t2;
    } else {
        p7 = (ts4_word)-9;
    }
    return p7;
}

/* Loader_DLL.xex 0x832A19E8: if_call_seq u32@0xf6c, u32@0xf6c, u32@0x110, fn_834E9458, u32@0xe0, u32@0xec8 */
ts4_word ts4l_if_call_seq_u32_offf6c_832A19E8(ts4_word a0)
{
    ts4_word h1;
    int t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 3780);
    if ((int)(a0 + 15984) != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 3948);
        if ((int)t2 != 0) {
            fn_834E9458((ts4_word)(a0 + 15984), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 272)));
            t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 224);
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 3784);
            t7 = *(ts4_word *)h1;
            t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 220);
            fn_834E9578((ts4_word)a0, (ts4_word)(t8 + (*(ts4_word *)((char *)(ts4_word)(a0) + 3776))), (ts4_word)(t7 + t5), (ts4_word)(t6 + t5), (ts4_word)0);
            t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 224);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 3784);
            t13 = *(ts4_word *)h1;
            t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 220);
            fn_834E9578((ts4_word)a0, (ts4_word)(t14 + (*(ts4_word *)((char *)(ts4_word)(a0) + 3776))), (ts4_word)(t13 + t11), (ts4_word)(t12 + t11), (ts4_word)1);
        }
        return 0;
    }
    return -9;
}

/* Loader_DLL.xex 0x832A24F8: if_call_seq u32@0x5510, u32@0x120, u32@0x120, u32@0x55c, u32@0x54c8, fn_832FA6A0 */
ts4_word ts4l_if_call_seq_u32_off5510_832A24F8(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    int t4;
    ts4_word t8;

    h1 = (ts4_word)(a0 + 15984);
    if ((int)h1 != 0) {
        t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 21776);
        t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 288);
        *(ts4_word *)((char *)(ts4_word)(a0) + 288) = (ts4_word)t1;
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(h1) + 1372);
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45228));
        *(ts4_word *)((char *)(ts4_word)(a0) + 21704) = (ts4_word)t3;
        if (((int)t4 == 0 && (int)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45372))) == 0) && (int)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45368))) == 0) {
            fn_832FA6A0((ts4_word)a0, (ts4_word)h1);
            t8 = fn_834CDEC8((ts4_word)a0, (ts4_word)h1, (ts4_word)a1);
            *(ts4_word *)((char *)(ts4_word)(a0) + 288) = (ts4_word)t2;
            return t8;
        }
        return 0;
    }
    return -9;
}

/* Loader_DLL.xex 0x83351840: if_call_seq u32@0xea8, u32@0x280, u32@0x567c, fn_83350E18, u32@0x0, u32@0x0 */
ts4_word ts4l_if_call_seq_u32_offea8_83351840(ts4_word a0, ts4_word a1)
{
    ts4_word p13;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t6;
    ts4_word t8;
    ts4_word t9;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 3752);
    if ((ts4_word)t1 == 0) {
        p13 = (ts4_word)1;
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(t1) + 640);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 22140);
        t6 = fn_83350E18((ts4_word)a0, (ts4_word)a1, (ts4_word)(t2 & 0xffff), (ts4_word)(*(unsigned short *)(((0) | 45400) + (char *)(ts4_word)(a0))), (ts4_word)(*(unsigned short *)((char *)(ts4_word)(a0) + ((0) | 45402))), (ts4_word)t3);
        if ((int)(*(ts4_word *)((char *)(ts4_word)(((a0 + 65536) + -20320)) + 0)) == 1) {
            *(ts4_word *)((char *)(ts4_word)(((a0 + 65536) + -20320)) + 0) = (ts4_word)0;
            t8 = *(ts4_word *)((char *)(ts4_word)(((0) | 45212)) + a0);
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45208));
            fn_8340C4F8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45204))), (ts4_word)t9, (ts4_word)t8);
        }
        p13 = (ts4_word)t6;
    }
    return p13;
}

/* Loader_DLL.xex 0x83492428: if_call_seq u32@0x970, fn_8348A410, ts4_call_seq_fn_830FA9F8_830F7A08, ts4_fn_8348AD98, ts4_tailcall_NetDll_XNetCleanup_830F7600, ts4_fn_8348AD98 */
ts4_word ts4l_if_call_seq_u32_off970_83492428(ts4_word a0)
{
    ts4_word h1;
    ts4_word p5;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    int t6;
    ts4_word t9;
    ts4_word t12;
    unsigned char t16;
    unsigned char t24;
    ts4_word t25;
    ts4_word t26;
    ts4_word t28;
    ts4_word t29;

    h1 = (ts4_word)(a0 + 144);
    t2 = fn_8348A410((ts4_word)h1, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 2416)));
    t3 = ts4_call_seq_fn_830FA9F8_830F7A08((ts4_word)t2);
    p5 = (ts4_word)t3;
    if (t3) {
        t4 = ts4_fn_8348AD98((ts4_word)t3);
        p5 = (ts4_word)t4;
    }
    t6 = ts4_tailcall_NetDll_XNetCleanup_830F7600((ts4_word)p5);
    if ((int)t6 != 0) {
        ts4_fn_8348AD98((ts4_word)t6);
    }
    t9 = *(ts4_word *)lbl_83544EBC;
    if (t9) {
        ts4l_holder_free_8348CDB8((ts4_word)(ts4_word)lbl_83544EBC);
    }
    t12 = *(ts4_word *)lbl_83544EC0;
    if ((ts4_word)t12 != 0) {
        ts4l_holder_free_8348CDB8((ts4_word)(ts4_word)lbl_83544EC0);
    }
    fn_8348C680((ts4_word)h1);
    t16 = *(unsigned char *)((char *)(ts4_word)(a0) + 142);
    if ((ts4_word)t16 != 0) {
        ts4l_if_atomic_interlocked_dec_830AF1B8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)));
    }
    ts4l_if_atomic_interlocked_dec_830AF1B8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 12)));
    ts4l_if_get_u32__imp_KeCertMonitorData_830AAC58((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
    t24 = *(unsigned char *)((char *)(ts4_word)(a0) + 142);
    if ((ts4_word)t24 == 0) {
        t25 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
        t26 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        *(ts4_word *)lbl_83544EC4 = (ts4_word)t25;
        *(ts4_word *)lbl_83544EC8 = (ts4_word)t26;
    }
    t28 = *(ts4_word *)((char *)(ts4_word)(a0) + 2424);
    *(ts4_word *)((char *)(ts4_word)(a0) + 2420) = (ts4_word)0;
    t29 = ts4_tailcall_fn_833E1758_833E0E88((ts4_word)t28);
    *(ts4_word *)((char *)(ts4_word)(a0) + 2424) = (ts4_word)0;
    return t29;
}
