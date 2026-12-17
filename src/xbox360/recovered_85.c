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

extern char g_ts4_event_value[];
extern char g_ts4_script_constants[];
extern char lbl_88CACF08[];
extern char lbl_88D45A60[];
ts4_word KeTlsGetValue();
ts4_word fn_88426FF8();
ts4_word fn_888B1F28();
ts4_word fn_888B3D60();
ts4_word fn_888B4108();
ts4_word fn_888B97E0();
void ts4_send_vectors_5392B268_888D9420(ts4_word, float);
void ts4_vec3_pair_hash_5392b268_888D93B8();

/* Swing_DLL.xex 0x884D1C60: loop_get u32@lbl_88CACF08, KeTlsGetValue, u32@0x20, u32@0x2c, u32@0x0, u32@0x14 */
ts4_word fn_884D1C60(ts4_word a0, int a1, int a2, ts4_word a3)
{
    ts4_word t824;
    ts4_word t724;
    ts4_word h3;
    ts4_word t624;
    ts4_word t524;
    ts4_word t324;
    ts4_word h2;
    ts4_word h1;
    int c10;
    ts4_word p9;
    ts4_word lv11;
    int lv12;
    ts4_word p14;
    int p15;
    ts4_word p23;
    ts4_word t3;
    ts4_word t2;
    ts4_word t18;

    if ((ts4_word)a1 == 4) {
        return (fn_88426FF8((ts4_word)a0, (ts4_word)a3, (ts4_word)4, (ts4_word)a2));
    }
    t324 = (*(ts4_word *)lbl_88CACF08);
    t2 = KeTlsGetValue((ts4_word)((t324)));
    h2 = (ts4_word)(32 + (char *)(ts4_word)(t2));
    h3 = (ts4_word)(0xfffffff0 & ((2 + a2) << 3));
    t3 = *(ts4_word *)h2;
    h1 = (ts4_word)(t3 + h3);
    if ((ts4_word)h1 <= (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 44))) {
        *(volatile ts4_word *)h2 = (ts4_word)h1;
        p9 = (ts4_word)t3;
    } else {
        t824 = (*(ts4_word *)((char *)(ts4_word)(t2) + 0));
        p9 = (ts4_word)(((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)(20 + (char *)(ts4_word)(t824)))))((ts4_word)t2, (ts4_word)h3));
    }
    if ((int)a2 > 0) {
        lv11 = (ts4_word)(p9 + -8);
        c10 = (ts4_word)a2;
        lv12 = (ts4_word)(a3 + -4);
        do {
            t524 = ((*(volatile ts4_word *)((char *)(ts4_word)((4 + lv12)) + 0)));
            *(ts4_u64 *)(0 + (char *)(ts4_word)((lv11 + 8))) = (ts4_u64)(t524);
            p15 = (ts4_word)(4 + lv12);
            p14 = (ts4_word)(lv11 + 8);
            lv11 = p14;
            lv12 = p15;
        } while (--c10 != 0);
    }
    fn_88426FF8((ts4_word)a0, (ts4_word)p9, (ts4_word)a1, (ts4_word)a2);
    t624 = (*(ts4_word *)lbl_88CACF08);
    t18 = KeTlsGetValue((ts4_word)t624);
    *(ts4_word *)((char *)(ts4_word)(t18) + 32) = (ts4_word)p9;
    p23 = (ts4_word)t18;
    if ((ts4_word)p9 == (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t18) + 40))) {
        t724 = (*(ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)(0 + (char *)(ts4_word)(t18)))) + 24));
        p23 = (ts4_word)(((ts4_word (*)(ts4_word, ts4_word))(t724))((ts4_word)t18, (ts4_word)p9));
    }
    return p23;
}

/* Swing_DLL.xex 0x888B9C48: if_call_seq u8@0x14e, u8@0x14c, u8@0x14c, fn_888B3D60, fn_888B4108, u32@0x6c */
ts4_word fn_888B9C48(int a0)
{
    float t1230;
    float t1130;
    float t1030;
    float t930;
    float t630;
    float t530;
    float t330;
    float t230;
    ts4_word h1;
    ts4_word p29;
    ts4_word p28;
    ts4_word p31;
    ts4_word t4;
    ts4_word t6;
    ts4_word t10;
    ts4_word t30;
    ts4_word t14;
    int t20;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 334);
    if ((*(unsigned char *)h1)) {
        t30 = fn_888B97E0((ts4_word)a0);
        *(unsigned char *)h1 = (unsigned char)0;
        p31 = (ts4_word)t30;
    } else {
        p29 = (ts4_word)a0;
        if (0 == (ts4_word)(*(unsigned char *)(332 + (char *)(ts4_word)(a0)))) {
            t4 = fn_888B3D60((ts4_word)a0);
            p28 = (ts4_word)(fn_888B4108((ts4_word)a0));
            if ((ts4_word)(0xff & t4) == 1) {
                t930 = (*(float *)((char *)(ts4_word)(a0) + 44));
                t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 108);
                *(float *)((char *)(ts4_word)(t6) + 0) = t930;
                t630 = (*(float *)(48 + (char *)(ts4_word)(a0)));
                *(float *)((char *)(ts4_word)(t6) + 4) = t630;
                *(float *)(8 + (char *)(ts4_word)(t6)) = ((*(float *)(52 + (char *)(ts4_word)(a0))));
                t1130 = (*(float *)(56 + (char *)(ts4_word)(a0)));
                t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 112);
                *(float *)((char *)(ts4_word)(t10) + 0) = t1130;
                t530 = (*(float *)((char *)(ts4_word)(a0) + 60));
                t230 = (t530);
                *(float *)(4 + (char *)(ts4_word)(t10)) = (t230);
                t330 = ((*(float *)(64 + (char *)(ts4_word)(a0))));
                *(float *)((char *)(ts4_word)(t10) + 8) = t330;
                t14 = *(ts4_word *)(116 + (char *)(ts4_word)(a0));
                t1230 = (*(float *)((char *)(ts4_word)(a0) + 68));
                *(float *)((char *)(ts4_word)(t14) + 0) = t1230;
                t1030 = (*(volatile float *)((char *)(ts4_word)(a0) + 72));
                *(float *)(4 + (char *)(ts4_word)(t14)) = (t1030);
                *(float *)((char *)(ts4_word)(t14) + 8) = (*(float *)((char *)(ts4_word)(a0) + 76));
                t20 = *(ts4_word *)((char *)(ts4_word)(a0) + 108);
                fn_888B1F28((ts4_word)a0, *(ts4_args3 *)((char *)(ts4_word)(a0) + 160), (ts4_word)t20, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 212)));
                p28 = (ts4_word)(fn_888B1F28((ts4_word)a0, *(ts4_args3 *)((char *)(ts4_word)(a0) + 172), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 112)), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 224))));
            }
            p29 = (ts4_word)p28;
        }
        p31 = (ts4_word)p29;
    }
    return p31;
}

/* Swing_DLL.xex 0x888DC320: if_call_seq g_ts4_script_constants, u32@lbl_88D45A60, u8@0x1e8, ts4_vec3_pair_hash_5392b268_888D93B8, ts4_send_vectors_5392B268_888D9420 */
void fn_888DC320(int a0, float f1)
{
    float t613;
    float t513;
    float pf8;
    ts4_word loc50[4];
    ts4_word loc60[6];
    float t3;

    t3 = *(float *)(1932 + (char *)(ts4_word)((ts4_word)g_ts4_script_constants));
    *(volatile float *)((char *)loc50 + 0) = ((*(float *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 884)));
    *(volatile float *)(4 + (char *)loc50) = t3;
    t613 = (*(float *)(480 + (char *)(ts4_word)((ts4_word)g_ts4_script_constants)));
    *(float *)(8 + (char *)loc50) = (t613);
    if ((*(unsigned char *)((char *)(ts4_word)((*(ts4_word *)lbl_88D45A60)) + 488))) {
        t513 = ((*(float *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 1936)));
        pf8 = (t513);
    } else {
        pf8 = (((((*(float *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 1940))))));
    }
    *(float *)((char *)loc60 + 8) = pf8;
    (void)loc60[2];
    (void)loc50[2];
    *(volatile float *)((char *)loc60 + 4) = t3;
    *(float *)((char *)loc60 + 0) = ((((*(float *)g_ts4_event_value))));
    ts4_vec3_pair_hash_5392b268_888D93B8((ts4_word)a0, *(ts4_args3 *)&loc50[0], *(ts4_args3 *)&loc60[0]);
    ts4_send_vectors_5392B268_888D9420((ts4_word)a0, f1);
}
