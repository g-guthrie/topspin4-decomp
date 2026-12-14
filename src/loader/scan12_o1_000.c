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

extern char lbl_830009E0[];
extern char lbl_830009F8[];
extern char lbl_830081F0[];
extern char lbl_8306F980[];
extern char lbl_835312C4[];
extern char lbl_83531690[];
ts4_word fn_830B3558();
ts4_word fn_830B3678();
ts4_word fn_830BA0C0();
ts4_word fn_830CC4C0();
ts4_word fn_830FBDA8();
ts4_word fn_830FFBE8();
ts4_word fn_831334E0();
ts4_word fn_8316F128();
ts4_word fn_8317EC40();
ts4_word fn_831F4D48();
ts4_word fn_832CD3E0();
double fn_833E1598(float);
ts4_word fn_833E3A30();
ts4_word fn_833E3AD0();
ts4_word fn_834107D8();
ts4_word fn_83411680();
ts4_word fn_83412960();
ts4_word fn_83412F28();
ts4_word fn_83495B00();
ts4_word fn_83495BC0();
ts4_word ts4_call_seq_fn_830FF250_83120EC8();
ts4_word ts4_get_u32_lbl_8354BA9C_83413808();
ts4_word ts4_get_u32_off18_830AF558();
ts4_word ts4_if_call_seq_fn_833E8350_833E9F90();
ts4_word ts4_tailcall_fn_8340F0C0_8340D118();
ts4_word ts4l_call_seq_u32_off18_830AF408();
ts4_word ts4l_crt_get_errno_from_oserr_833E9F20();
ts4_word ts4l_if_atomic_interlocked_dec_830AF1B8();
ts4_word ts4l_if_get_KeGetCurrentProcessType_830CD748();
ts4_word ts4l_import_XNetLogonGetTitleID_83516BE8();
ts4_word ts4l_pool_free_83183080();

/* Loader_DLL.xex 0x830BA2F0: if_call_seq u8@0x2abd, u32@0x35a0, u32@0x98, u32@0x98, ts4l_if_get_KeGetCurrentProcessType_830CD748, fn_830CC4C0 */
ts4_word ts4l_if_call_seq_u8_off2abd_830BA2F0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word h1;
    ts4_word p7;
    ts4_word p9;
    ts4_word p23;
    ts4_word loc50[4];
    unsigned char t1;
    ts4_word t2;
    ts4_word t8;
    ts4_word t4;
    ts4_word t6;
    ts4_word t5;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 10941);
    if ((int)(t1 & 0x20) != 0) {
        p23 = (ts4_word)0;
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 13728);
        loc50[0] = (ts4_word)(a1 << 2);
        if ((ts4_word)t2 == 0) {
            t8 = fn_830BA0C0((ts4_word)a0, (ts4_word)1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a2);
            p9 = (ts4_word)t8;
        } else {
            t4 = *(ts4_word *)((char *)(ts4_word)(t2) + 152);
            if ((ts4_word)t4 != 0) {
                t6 = fn_830CC4C0((ts4_word)a0, (ts4_word)1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a2);
                p7 = (ts4_word)t6;
            } else {
                t5 = ts4l_if_get_KeGetCurrentProcessType_830CD748((ts4_word)t2, (ts4_word)1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a2);
                p7 = (ts4_word)t5;
            }
            p9 = (ts4_word)p7;
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 15144);
        t11 = loc50[0];
        t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 15148);
        h1 = (ts4_word)(t10 + t11);
        *(ts4_word *)((char *)(ts4_word)(a0) + 15144) = (ts4_word)h1;
        if ((ts4_word)h1 > (ts4_word)t12 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 13408)) == 0) {
            t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
            t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 15136);
            t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 15116);
            *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)(t14 + 160);
            *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)t14;
            if ((ts4_word)t15 != (ts4_word)t16) {
                *(ts4_word *)((char *)(ts4_word)(a0) + 15128) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 15120));
            }
        }
        if ((ts4_word)p9 == 0) {
            *(unsigned char *)((char *)(ts4_word)(a0) + 10941) = (unsigned char)((*(unsigned char *)((char *)(ts4_word)(a0) + 10941)) | 32);
        }
        p23 = (ts4_word)p9;
    }
    return p23;
}

/* Loader_DLL.xex 0x830C2AB0: get u32@0x4db4, u32@0x0, u32@0x4db4 */
void ts4l_get_u32_off4db4_830C2AB0(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 19892);
    *(ts4_word *)((char *)(ts4_word)(a0) + 19892) = (ts4_word)((a1 & 249) | (t1 & 0xffffff07));
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(a1 & 0x1);
    return;
}

/* Loader_DLL.xex 0x830C73A8: get u32@0x4db4, u32@0x0, u32@0x4db4 */
void ts4l_get_u32_off4db4_830C73A8(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 19892);
    *(ts4_word *)((char *)(ts4_word)(a0) + 19892) = (ts4_word)((a1 & 249) | (t1 & 0xffffff07));
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(a1 & 0x1);
    return;
}

/* Loader_DLL.xex 0x830E0030: loop_get u32@0x0 */
ts4_word ts4l_loop_get_u32_off0_830E0030(ts4_word a0)
{
    ts4_word c1;
    ts4_word lv2;
    ts4_word lv3;
    ts4_word p5;
    ts4_word p6;
    ts4_word p7;
    ts4_word t4;

    c1 = (ts4_word)64;
    lv3 = (ts4_word)0;
    lv2 = (ts4_word)(a0 + 4);
    do {
        t4 = *(ts4_word *)((char *)(ts4_word)(lv2) + 0);
        p5 = (ts4_word)lv3;
        if ((ts4_word)lv3 <= (ts4_word)t4) {
            p5 = (ts4_word)t4;
        }
        p6 = (ts4_word)(lv2 + 12);
        p7 = (ts4_word)p5;
        lv2 = p6;
        lv3 = p7;
    } while (0 != --c1);
    return lv3;
}

/* Loader_DLL.xex 0x830FC1D8: if_call_seq ts4l_import_XNetLogonGetTitleID_83516BE8, fn_830FBDA8 */
ts4_word ts4l_if_call_seq_ts4l_import_XNetLogonGetTitleID_83516BE8_830FC1D8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word p3;
    ts4_word t2;

    if ((int)(0xffff & a3) != 0 && (ts4_word)a2 != 0) {
        t2 = fn_830FBDA8((ts4_word)a0, (ts4_word)(ts4l_import_XNetLogonGetTitleID_83516BE8((ts4_word)9)), (ts4_word)-1, (ts4_word)-1, (ts4_word)a1, (ts4_word)a3, (ts4_word)a2, (ts4_word)a4, (ts4_word)a5);
        p3 = (ts4_word)t2;
    } else {
        p3 = (ts4_word)87;
    }
    return p3;
}

/* Loader_DLL.xex 0x830FC5D0: if_get u32@0xc, u32@0x8, u32@0x8, u32@0xc */
ts4_word ts4l_if_get_u32_offc_830FC5D0(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word t1;
    int t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    h1 = (ts4_word)(a1 + t1);
    if ((int)h1 < 0) {
        return ((2147483648) | 16389);
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)h1 > (int)t3) {
        return ((2149056512) | 8193);
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)h1;
    return 0;
}

/* Loader_DLL.xex 0x830FD3F0: if_call_seq ts4_call_seq_fn_830FF250_83120EC8, u32@0x0, u32@0x4, u32@0xf0, u32@0x4, u32@0xf0 */
ts4_word ts4l_if_call_seq_ts4_call_seq_fn_830FF250_83120EC8_830FD3F0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p9;
    ts4_word t1;
    int t5;

    (void)a0;
    t1 = ts4_call_seq_fn_830FF250_83120EC8((ts4_word)a1);
    if ((ts4_word)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a2) + 0)) == 1) {
        t5 = *(ts4_word *)((char *)(ts4_word)(a2) + 4);
        if ((int)t5 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t1) + 240) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 240)) | 16384);
        } else {
            *(ts4_word *)((char *)(ts4_word)(t1) + 240) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 240)) & 0xffffbfff);
            fn_831334E0((ts4_word)t1);
        }
        p9 = (ts4_word)0;
    } else {
        p9 = (ts4_word)((2147942400) | 87);
    }
    return p9;
}

/* Loader_DLL.xex 0x83101A60: if_get u32@0x0, u32@0x4, u32@0xc, u32@0x4, u32@0xc, u32@0xc */
ts4_word ts4l_if_get_u32_off0_83101A60(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word p6;
    int t4;
    ts4_word t7;

    (void)a0;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((ts4_word)a1 != 0 && (int)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0)) == 1) {
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(a2) + 4);
        if ((int)t4 != 0) {
            p6 = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 12)) | 1);
        } else {
            p6 = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 12)) & 0xfffffffe);
        }
        *(volatile ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)p6;
        t7 = *(volatile ts4_word *)((char *)(ts4_word)(a1) + 16);
        if ((ts4_word)t7 != 0) {
            *(volatile ts4_word *)((char *)(ts4_word)(t7) + 132) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t7) + 132)) | 1);
        }
        return 0;
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x83102188: if_call_seq u32@0x4, u32@0x10, u32@0x8, u32@0x4, u32@0x4, u32@0x8 */
ts4_word ts4l_if_call_seq_u32_off4_83102188(ts4_word a0, ts4_word a1)
{
    ts4_word p14;
    ts4_word p17;
    ts4_word p18;
    ts4_word t1;
    ts4_word t7;
    int t9;
    int t12;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    if ((ts4_word)t1 != 2051) {
        p17 = (ts4_word)0;
        if ((ts4_word)t1 == 2052) {
            t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
            *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
            t9 = fn_830FFBE8((ts4_word)(a0 + 4), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 4)));
            if ((int)t9 >= 0) {
                t12 = *(ts4_word *)((char *)(ts4_word)(t7) + 8);
                if ((int)t12 != 0) {
                    p14 = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) | 1);
                } else {
                    p14 = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) & 0xfffffffe);
                }
                *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)p14;
                *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 12));
                *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 16));
            }
            p17 = (ts4_word)t9;
        }
        p18 = (ts4_word)p17;
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
        *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(t2) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
        *(ts4_word *)((char *)(ts4_word)(t2) + 8) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) & 0x1);
        *(ts4_word *)((char *)(ts4_word)(t2) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 12));
        *(ts4_word *)((char *)(ts4_word)(t2) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 16));
        p18 = (ts4_word)0;
    }
    return p18;
}

/* Loader_DLL.xex 0x8311A170: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_8311A170(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 2) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 2) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    return;
}

/* Loader_DLL.xex 0x8311A1B8: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_8311A1B8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 3) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 3) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    *(ts4_word *)((char *)(ts4_word)(((a1 << 3) + t6)) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 4));
    return;
}

/* Loader_DLL.xex 0x8311D620: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_8311D620(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 2) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 2) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    return;
}

/* Loader_DLL.xex 0x8311FAC0: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_8311FAC0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 2) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 2) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    return;
}

/* Loader_DLL.xex 0x83122D70: get  */
void ts4l_get_83122D70(ts4_word a0, ts4_word a1)
{
    float t1;
    float t2;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile float *)((char *)(ts4_word)(a0) + 0);
    *(float *)((char *)(ts4_word)(a0) + 0) = (t1 + t2);
    *(float *)((char *)(ts4_word)(a0) + 4) = ((*(float *)((char *)(ts4_word)(a1) + 4)) + (*(float *)((char *)(ts4_word)(a0) + 4)));
    return;
}

/* Loader_DLL.xex 0x8312CEB8: get  */
void ts4l_get_8312CEB8(ts4_word a0, int a1, ts4_word a2, ts4_word a3)
{
    float t213;
    float t113;
    float t4;
    float t7;
    float t8;
    float t10;
    float t13;

    (void)a0;
    *(float *)((char *)(ts4_word)(a3) + 0) = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(float *)((char *)(ts4_word)(a3) + 4) = (*(float *)((char *)(ts4_word)(a1) + 4));
    t113 = (*(float *)((char *)(ts4_word)(a1) + 8));
    *(float *)((char *)(ts4_word)(a3) + 8) = t113;
    t4 = *(float *)((char *)(ts4_word)(a2) + 0);
    t213 = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(float *)((char *)(ts4_word)(a3) + 12) = (t213 + t4);
    *(float *)((char *)(ts4_word)(a3) + 16) = (*(float *)((char *)(ts4_word)(a1) + 4));
    t7 = *(float *)((char *)(ts4_word)(a3) + 8);
    *(float *)((char *)(ts4_word)(a3) + 20) = t7;
    t8 = *(float *)((char *)(ts4_word)(a2) + 0);
    *(float *)((char *)(ts4_word)(a3) + 24) = ((*(float *)((char *)(ts4_word)(a1) + 0)) + t8);
    t10 = *(float *)((char *)(ts4_word)(a2) + 4);
    *(float *)((char *)(ts4_word)(a3) + 28) = ((*(float *)((char *)(ts4_word)(a1) + 4)) + t10);
    *(float *)((char *)(ts4_word)(a3) + 32) = t7;
    *(float *)((char *)(ts4_word)(a3) + 36) = (*(float *)((char *)(ts4_word)(a1) + 0));
    t13 = *(float *)((char *)(ts4_word)(a1) + 4);
    *(float *)((char *)(ts4_word)(a3) + 40) = (t13 + (*(float *)((char *)(ts4_word)(a2) + 4)));
    *(float *)((char *)(ts4_word)(a3) + 44) = t7;
    return;
}

/* Loader_DLL.xex 0x8313FFD0: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_8313FFD0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 2) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 2) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    return;
}

/* Loader_DLL.xex 0x83145970: if_get u32@0x0, u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8 */
void ts4l_if_get_u32_off0_83145970(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)(((int)a1 * 12) + t1);
    if ((int)h1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(h1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 0));
        *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 4));
        *(ts4_word *)((char *)(ts4_word)(h1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)((a1 << 2) + t6) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(((a1 << 2) + t6)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a3) + 0));
    return;
}

/* Loader_DLL.xex 0x8314E3A0: if_get u32@lbl_835312C4, u32@0x0, u32@0xc0, vcall, u32@0x0, u32@0x10 */
ts4_word ts4l_if_get_u32_lbl_835312C4_8314E3A0(ts4_word a0, ts4_word a1, int a2)
{
    ts4_word t104;
    ts4_word p8;
    ts4_word t1;
    ts4_word t4;

    t1 = *(volatile ts4_word *)lbl_835312C4;
    if ((ts4_word)t1 == 0) {
        p8 = (ts4_word)((2147483648) | 65535);
    } else {
        t104 = (*(ts4_word *)((char *)(ts4_word)(t1) + 0));
        t4 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)(t104) + 192))))((ts4_word)t1);
        p8 = (ts4_word)(((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t4) + 0))) + 16))))((ts4_word)t4, (ts4_word)a0, (ts4_word)a1, (ts4_word)a2));
    }
    return p8;
}

/* Loader_DLL.xex 0x8316CC38: call_seq u32@0x28, fn_833E3AD0, u32@0x28, u32@0x34, u32@0x30 */
ts4_word ts4l_call_seq_u32_off28_8316CC38(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    ts4_word t2;
    ts4_word t3;

    t2 = fn_833E3AD0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 40)), (ts4_word)a1, (ts4_word)a2);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    h1 = (ts4_word)(a2 + t3);
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)h1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)h1;
    return t2;
}

/* Loader_DLL.xex 0x8317ECE8: if_call_seq u16@0x0, u16@0x10, lbl_83531690, fn_8316F128, fn_8317EC40 */
ts4_word ts4l_if_call_seq_u16_off0_8317ECE8(ts4_word a0, ts4_word a1)
{
    ts4_word p3;
    ts4_word p4;
    ts4_word p5;
    ts4_word loc50[4];
    int t1;
    ts4_word t6;

    t1 = *(unsigned short *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_word)t1 == 357) {
        p4 = (ts4_word)32;
    } else {
        if ((ts4_word)t1 == 1) {
            p3 = (ts4_word)18;
        } else {
            p3 = (ts4_word)((*(unsigned short *)((char *)(ts4_word)(a0) + 16)) + 18);
        }
        p4 = (ts4_word)p3;
    }
    p5 = (ts4_word)p4;
    loc50[0] = (ts4_word)p4;
    if ((ts4_word)p4 < 40) {
        p5 = (ts4_word)40;
        loc50[0] = (ts4_word)40;
    }
    t6 = fn_8316F128((ts4_word)(ts4_word)lbl_83531690, (ts4_word)p5, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((int)t6 != 0) {
        fn_8317EC40((ts4_word)a0, (ts4_word)t6, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a1);
    }
    return t6;
}

/* Loader_DLL.xex 0x831834A8: if_call_seq u32@0x30, u32@0x50, u32@0x54, ts4l_pool_free_83183080, u32@0x30, fn_833E3A30 */
ts4_word ts4l_if_call_seq_u32_off30_831834A8(ts4_word a0)
{
    ts4_word t1;
    float t2;
    float t3;
    float t4;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
    t2 = *(float *)lbl_830009F8;
    t3 = *(float *)lbl_830081F0;
    t4 = *(float *)lbl_830009E0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 88) = t2;
    *(float *)((char *)(ts4_word)(a0) + 92) = t3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 96) = t4;
    if ((ts4_word)t1 != 0) {
        ts4l_pool_free_83183080((ts4_word)t1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)0;
    }
    t7 = fn_833E3A30((ts4_word)(a0 + 40), (ts4_word)0, (ts4_word)40);
    return t7;
}

/* Loader_DLL.xex 0x831F5490: if_set fn_831F4D48, u32@0xb8, u32@0x108, u32@0x108, u32@0x0, u32@0x8 */
void ts4l_if_set_fn_831F4D48_831F5490(ts4_word a0)
{
    ts4_word p18;
    ts4_word t1;
    ts4_word t3;
    ts4_word t4;
    int t5;
    ts4_word t6;
    ts4_word t10;
    ts4_word t11;
    ts4_word t13;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;

    t1 = fn_831F4D48((ts4_word)(a0 + 132));
    *(ts4_word *)((char *)(ts4_word)(a0) + 184) = (ts4_word)t1;
    if ((int)t1 != 0) {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 264);
        if ((ts4_word)t3 != 0) {
            t5 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
            t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 0);
            t6 = *(ts4_word *)((char *)(ts4_word)(t1) + 4);
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t4) + 32))))((ts4_word)t3, (ts4_word)t6, (ts4_word)t5);
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
        t11 = *(ts4_word *)((char *)(ts4_word)(t10) + 16);
        *(ts4_word *)((char *)(ts4_word)(a0) + 188) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t10) + 0)) + t11);
        t15 = *(ts4_word *)((char *)(ts4_word)(t10) + 28);
        t13 = *(ts4_word *)((char *)(ts4_word)(t10) + 0);
        t14 = *(ts4_word *)((char *)(ts4_word)(t10) + 16);
        t16 = *(ts4_word *)((char *)(ts4_word)(t10) + 24);
        if ((ts4_word)(t14 + t13) < (ts4_word)((t15 + t16) + t13)) {
            p18 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t10) + 32));
        } else {
            p18 = (ts4_word)0;
        }
        *(ts4_word *)(192 + (char *)(ts4_word)(a0)) = (ts4_word)p18;
    }
    return;
}

/* Loader_DLL.xex 0x8321F930: if_call_seq u32@0x38, fn_830B3678, u32@0x38, fn_830B3558, u32@0x40, ts4l_call_seq_u32_off18_830AF408 */
ts4_word ts4l_if_call_seq_u32_off38_8321F930(ts4_word a0)
{
    ts4_word h1;
    ts4_word loc50[1];
    ts4_word loc54[1];
    ts4_word t1;
    ts4_word t2;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 64);
    if ((ts4_word)t1 != 0) {
        t2 = fn_830B3678((ts4_word)t1, (ts4_word)0, (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0]);
        fn_830B3558((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 56)), (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)1);
        fn_833E3AD0((ts4_word)(ts4l_call_seq_u32_off18_830AF408((ts4_word)(*(ts4_word *)h1), (ts4_word)0, (ts4_word)120, (ts4_word)0)), (ts4_word)(a0 + 144), (ts4_word)120);
        ts4_get_u32_off18_830AF558((ts4_word)(*(ts4_word *)h1));
        t10 = loc50[0];
        t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
        t12 = loc54[0];
        fn_830B3558((ts4_word)t11, (ts4_word)0, (ts4_word)t2, (ts4_word)t12, (ts4_word)t10, (ts4_word)1);
        if ((ts4_word)t2 != 0) {
            ts4l_if_atomic_interlocked_dec_830AF1B8((ts4_word)t2);
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x8327F9B0: if_call_seq ts4_get_u32_lbl_8354BA9C_83413808, fn_83411680, ts4_get_u32_lbl_8354BA9C_83413808, fn_83412F28 */
ts4_word ts4l_if_call_seq_ts4_get_u32_lbl_8354BA9C_83413808_8327F9B0(ts4_word a0, int a1)
{
    ts4_word p5;
    ts4_word t4;
    ts4_word t2;

    if (0 != (ts4_word)a0) {
        t4 = fn_83412F28((ts4_word)(ts4_get_u32_lbl_8354BA9C_83413808()), (ts4_word)0, (ts4_word)a0, (ts4_word)a1);
        p5 = (ts4_word)t4;
    } else {
        t2 = fn_83411680((ts4_word)(ts4_get_u32_lbl_8354BA9C_83413808()), (ts4_word)0, (ts4_word)a1);
        p5 = (ts4_word)t2;
    }
    return p5;
}

/* Loader_DLL.xex 0x832A15E8: if_call_seq u32@0x3cb0, u32@0x3cb0, fn_83495B00, fn_83495BC0, u16@0x34, u32@0xe0 */
ts4_word ts4l_if_call_seq_u32_off3cb0_832A15E8(ts4_word a0)
{
    ts4_word h1;
    ts4_word p13;
    int t2;
    unsigned short t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;

    h1 = (ts4_word)(a0 + 15984);
    if ((int)h1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 15536);
        if ((int)t2 == 7) {
            fn_83495BC0((ts4_word)a0, (ts4_word)h1);
        } else {
            fn_83495B00((ts4_word)a0, (ts4_word)h1);
        }
        t6 = *(unsigned short *)((char *)(ts4_word)(h1) + 52);
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 224);
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 3784);
        t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 3780);
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 3776);
        fn_832CD3E0((ts4_word)a0, (ts4_word)h1, (ts4_word)(t10 + (*(ts4_word *)((char *)(ts4_word)(a0) + 220))), (ts4_word)(t9 + t7), (ts4_word)(t8 + t7), (ts4_word)0, (ts4_word)((t6) >> 1));
        p13 = (ts4_word)0;
    } else {
        p13 = (ts4_word)-9;
    }
    return p13;
}

/* Loader_DLL.xex 0x833E1728: call_seq fn_833E1598 */
double ts4l_call_seq_fn_833E1598_833E1728(float f1)
{

    return ((*(double *)lbl_8306F980) * (fn_833E1598(f1)));
}


/* Loader_DLL.xex 0x83415CD0: call_seq ts4_get_u32_lbl_8354BA9C_83413808, fn_834107D8 */
ts4_word ts4l_call_seq_ts4_get_u32_lbl_8354BA9C_83413808_83415CD0(ts4_word a0)
{
    ts4_word t2;

    t2 = fn_834107D8((ts4_word)(ts4_get_u32_lbl_8354BA9C_83413808()), (ts4_word)0, (ts4_word)a0);
    return t2;
}
