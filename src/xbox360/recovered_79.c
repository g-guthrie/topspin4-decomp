/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88084AC4[];
extern char lbl_88089F34[];
ts4_word fn_8830D780();
ts4_word fn_8830DB50(ts4_word, ts4_word, float, float, ts4_word);
ts4_word fn_88396FD0(ts4_word, float, float, float, float);

/* Swing_DLL.xex 0x8830E6C8: if_call_seq u8@0x15, u32@0x5630, u32@0x4b0, fn_8830D780, u32@0x4b0, fn_8830DB50 */
ts4_word fn_8830E6C8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p55;
    ts4_word p56;
    unsigned char t1;
    ts4_word t2;
    float t3;
    ts4_word t8;
    float t9;
    float t10;
    ts4_word t15;
    float t16;
    float t17;
    ts4_word t24;
    float t25;
    float t26;
    ts4_word t33;
    float t34;
    float t35;
    float t38;
    ts4_word t44;
    float t45;
    float t46;
    ts4_word t53;
    ts4_word t54;

    (void)a2;
    (void)a3;
    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 21);
    if ((ts4_word)t1 != 0) {
        p56 = (ts4_word)32;
    } else {
        *(ts4_word *)((char *)(ts4_word)(a0) + 22064) = (ts4_word)a1;
        switch ((ts4_word)(a1)) {
            case 0:
            p55 = (ts4_word)0;
            break;
            case 1:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)1;
            t2 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t2;
            break;
            case 2:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)2;
            t3 = (0.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, ((-1.0f)), t3, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, ((1.0f)), t3, (ts4_word)1);
            t8 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t8;
            break;
            case 3:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)4;
            t9 = (1.0f);
            t10 = (-1.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, t10, t9, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, t9, t9, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)4, t10, t10, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)5, t9, t10, (ts4_word)1);
            t15 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t15;
            break;
            case 4:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)5;
            t16 = (1.0f);
            t17 = (-1.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, t17, t16, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, t16, t16, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)2, ((0.0f)), t16, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)4, t17, t17, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)5, t16, t17, (ts4_word)1);
            t24 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t24;
            break;
            case 5:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)6;
            t25 = (1.0f);
            t26 = (-1.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, t26, t25, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, t25, t25, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)2, ((0.0f)), t25, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)4, t26, t26, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)5, t25, t26, (ts4_word)1);
            t33 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t33;
            break;
            case 6:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)8;
            t34 = (1.0f);
            t35 = (-1.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, t35, t34, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, t34, t34, (ts4_word)1);
            t38 = (0.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)2, t38, t34, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)4, t35, t35, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)5, t34, t35, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)6, t35, t38, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)7, t34, t38, (ts4_word)1);
            t44 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t44;
            break;
            case 7:
            *(ts4_word *)((char *)(ts4_word)(a0) + 1200) = (ts4_word)2;
            t45 = (1.0f);
            t46 = (-1.0f);
            fn_8830DB50((ts4_word)a0, (ts4_word)0, t46, t45, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)1, t45, t45, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)2, ((0.0f)), t45, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)4, t46, t46, (ts4_word)1);
            fn_8830DB50((ts4_word)a0, (ts4_word)5, t45, t46, (ts4_word)1);
            t53 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t53;
            break;
            default:
            t54 = fn_8830D780((ts4_word)a0);
            p55 = (ts4_word)t54;
            break;
        }
        p56 = (ts4_word)p55;
    }
    return p56;
}

/* Swing_DLL.xex 0x8833B1C0: if_call_seq u32@0x6e8, u32@0x6e8, u32@0x770, fn_88396FD0 */
ts4_word fn_8833B1C0(ts4_word a0, ts4_word a1)
{
    float t1;
    float t2;
    float t3;
    ts4_word t5;
    ts4_word t7;
    ts4_word t8;
    float t9;
    float t10;
    float t11;

    t1 = *(float *)((char *)(ts4_word)(a1) + 32);
    t2 = (0.0f);
    if (!(t1 < t2)) {
        t3 = (0.10000000149011612f);
        if (t1 > t3) {
            *(float *)((char *)(ts4_word)(a1) + 32) = t3;
        }
    } else {
        *(float *)((char *)(ts4_word)(a1) + 32) = t2;
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 1768);
    *(float *)((char *)(ts4_word)(t5) + 32) = (*(float *)((char *)(ts4_word)(a1) + 32));
    t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 1768);
    t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 1904);
    t9 = *(float *)((char *)(ts4_word)(t7) + 32);
    t10 = *(float *)((char *)(ts4_word)(t7) + 24);
    t11 = (1.2899999618530273f);
    fn_88396FD0((ts4_word)(a0 + 312), (t9 + t10), ((0.018699999898672104f)), t11, ((float)((double)((ts4_s64)(int)t8))));
    return 0;
}

/* Swing_DLL.xex 0x88483650: set u32@0xc, lbl_88084AC4, u16@0x6, u32@0x0, u32@0x28, u8@0x10 */
void fn_88483650(ts4_word a0, ts4_word a1)
{
    float t1;
    float t2;
    float t3;

    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)a1;
    t1 = (0.0f);
    t2 = (-1.0f);
    t3 = (9.999999747378752e-05f);
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88084AC4;
    *(float *)((char *)(ts4_word)(a0) + 24) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 32) = t2;
    *(unsigned char *)((char *)(ts4_word)(a0) + 16) = (unsigned char)1;
    *(float *)((char *)(ts4_word)(a0) + 36) = t3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    return;
}

/* Swing_DLL.xex 0x884C16C8: get lbl_88089F34, u16@0x6, u32@0x0 */
void fn_884C16C8(ts4_word a0)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;

    t1 = (1000.0f);
    t2 = (4000.0f);
    t3 = (6000.0f);
    t4 = (800.0f);
    t5 = (1.0f);
    t6 = (0.0f);
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    t7 = (2000.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88089F34;
    *(float *)((char *)(ts4_word)(a0) + 8) = t1;
    *(float *)((char *)(ts4_word)(a0) + 12) = t2;
    *(float *)((char *)(ts4_word)(a0) + 16) = t3;
    *(float *)((char *)(ts4_word)(a0) + 20) = t4;
    *(float *)((char *)(ts4_word)(a0) + 24) = t5;
    *(float *)((char *)(ts4_word)(a0) + 28) = t5;
    *(float *)((char *)(ts4_word)(a0) + 32) = t6;
    *(float *)((char *)(ts4_word)(a0) + 36) = t6;
    *(float *)((char *)(ts4_word)(a0) + 40) = t6;
    *(float *)((char *)(ts4_word)(a0) + 44) = t7;
    return;
}

/* Swing_DLL.xex 0x884C19A0: get  */
float fn_884C19A0(float f1, float f2, float f3, float f4)
{
    float t1;
    float t2;
    float t3;

    t1 = (1.6050000190734863f);
    t2 = (0.2777777910232544f);
    t3 = (60.0f);
    return ((f3 / (((((f1 * t1) * t2) / f2) * t3) * ((0.15915493667125702f)))) / f4);
}
