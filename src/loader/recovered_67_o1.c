/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830088C4[];
extern char lbl_830088D8[];
extern char lbl_830088EC[];
extern char lbl_835280C8[];
extern char lbl_83531690[];
ts4_word fn_8316F010();
ts4_word fn_831B0CA0();
ts4_word fn_833E3A30();
double fn_833E4DA0(float);
void ts4_set_u32_off4_831A5178();

/* Loader_DLL.xex 0x830FE6D8: get u32@0x1c */
void fn_830FE6D8(ts4_word a0)
{
    float t1;
    float t2;
    float t3;
    float t4;

    t1 = (0.0f);
    t2 = (3.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)0;
    t3 = (0.019999999552965164f);
    t4 = (20.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 8) = t1;
    *(float *)((char *)(ts4_word)(a0) + 12) = t1;
    *(float *)((char *)(ts4_word)(a0) + 16) = t2;
    *(float *)((char *)(ts4_word)(a0) + 20) = t3;
    *(float *)((char *)(ts4_word)(a0) + 24) = t4;
    return;
}

/* Loader_DLL.xex 0x8315FD40: if_get  */
ts4_word fn_8315FD40(ts4_word a0)
{
    float pf3;
    float t1;
    float t2;

    t1 = *(float *)((char *)(ts4_word)(a0) + 24);
    t2 = *(float *)((char *)(ts4_word)(a0) + 8);
    pf3 = t1;
    if (!(t1 > t2)) {
        pf3 = t2;
    }
    return ((ts4_word)((pf3 * ((8.0f)))) + 7);
}

/* Loader_DLL.xex 0x83183288: call_seq lbl_835280C8, ts4_set_u32_off4_831A5178, lbl_830088EC, lbl_830088D8, u32@0x0, lbl_830088C4 */
ts4_word fn_83183288(ts4_word a0)
{
    float t2;
    float t3;
    float t4;

    ts4_set_u32_off4_831A5178((ts4_word)a0, (ts4_word)(ts4_word)lbl_835280C8);
    t2 = (0.0009765625f);
    t3 = (0.0f);
    t4 = (1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_830088EC;
    *(float *)((char *)(ts4_word)(a0) + 88) = t3;
    *(float *)((char *)(ts4_word)(a0) + 92) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(ts4_word)lbl_830088D8;
    *(float *)((char *)(ts4_word)(a0) + 96) = t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)(ts4_word)lbl_830088C4;
    *(float *)((char *)(ts4_word)(a0) + 100) = t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    fn_8316F010((ts4_word)(ts4_word)lbl_83531690);
    fn_833E3A30((ts4_word)(a0 + 40), (ts4_word)0, (ts4_word)40);
    return a0;
}

/* Loader_DLL.xex 0x83184FE8: call_seq fn_833E4DA0 */
float fn_83184FE8(float f1)
{
    double t2;

    t2 = fn_833E4DA0((f1 * ((0.0027777778450399637f))));
    return (f1 - (((float)t2) * ((360.0f))));
}

/* Loader_DLL.xex 0x831A3220: call_seq fn_833E4DA0 */
float fn_831A3220(float f1)
{
    double t2;

    t2 = fn_833E4DA0((f1 * ((0.0027777778450399637f))));
    return (f1 - (((float)t2) * ((360.0f))));
}

/* Loader_DLL.xex 0x831B2268: call_seq fn_831B0CA0 */
ts4_word fn_831B2268(ts4_word a0, float f1)
{
    float t1;
    float t2;

    *(float *)((char *)(ts4_word)(a0) + 0) = f1;
    t1 = (0.5f);
    t2 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 4) = (f1 * t1);
    *(float *)((char *)(ts4_word)(a0) + 8) = t2;
    *(float *)((char *)(ts4_word)(a0) + 12) = t2;
    *(float *)((char *)(ts4_word)(a0) + 16) = t2;
    *(float *)((char *)(ts4_word)(a0) + 20) = t2;
    *(float *)((char *)(ts4_word)(a0) + 24) = t2;
    *(float *)((char *)(ts4_word)(a0) + 28) = t2;
    *(float *)((char *)(ts4_word)(a0) + 32) = t2;
    *(float *)((char *)(ts4_word)(a0) + 36) = t2;
    fn_831B0CA0();
    return a0;
}

/* Loader_DLL.xex 0x8343C2E8: if_get u32@0x4 */
void fn_8343C2E8(ts4_word a0)
{
    float pf4;
    ts4_word t1;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    float t10;
    float t11;
    float t12;
    float t13;
    float t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)(t1 & 0xfffffe3f) == (int)((438304768) | 19)) {
        pf4 = ((15.0f));
    } else {
        pf4 = ((255.0f));
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 48);
    t6 = *(float *)((char *)(ts4_word)(a0) + 40);
    *(float *)((char *)(ts4_word)(a0) + 128) = pf4;
    t7 = *(float *)((char *)(ts4_word)(a0) + 36);
    t8 = *(float *)((char *)(ts4_word)(a0) + 44);
    t9 = (0.5f);
    t10 = (63.0f);
    t11 = (1.0f);
    t12 = (31.0f);
    *(float *)((char *)(ts4_word)(a0) + 132) = (t11 / pf4);
    t13 = (0.032258063554763794f);
    t14 = (0.01587301678955555f);
    *(float *)((char *)(ts4_word)(a0) + 36) = (((float)((double)((ts4_s64)(int)(int)(((t7 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 40) = (((float)((double)((ts4_s64)(int)(int)(((t6 * t10) + t9))))) * t14);
    *(float *)((char *)(ts4_word)(a0) + 44) = (((float)((double)((ts4_s64)(int)(int)(((t8 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 48) = (((float)((double)((ts4_s64)(int)(int)(((t5 * pf4) + t9))))) * (t11 / pf4));
    return;
}

/* Loader_DLL.xex 0x83483608: if_get u32@0x4 */
void fn_83483608(ts4_word a0)
{
    float pf4;
    int t1;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    float t10;
    float t11;
    float t12;
    float t13;
    float t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)t1 == (int)((438304768) | 339)) {
        pf4 = ((15.0f));
    } else {
        pf4 = ((255.0f));
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 48);
    t6 = *(float *)((char *)(ts4_word)(a0) + 40);
    *(float *)((char *)(ts4_word)(a0) + 128) = pf4;
    t7 = *(float *)((char *)(ts4_word)(a0) + 36);
    t8 = *(float *)((char *)(ts4_word)(a0) + 44);
    t9 = (0.5f);
    t10 = (63.0f);
    t11 = (1.0f);
    t12 = (31.0f);
    *(float *)((char *)(ts4_word)(a0) + 132) = (t11 / pf4);
    t13 = (0.032258063554763794f);
    t14 = (0.01587301678955555f);
    *(float *)((char *)(ts4_word)(a0) + 36) = (((float)((double)((ts4_s64)(int)(int)(((t7 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 40) = (((float)((double)((ts4_s64)(int)(int)(((t6 * t10) + t9))))) * t14);
    *(float *)((char *)(ts4_word)(a0) + 44) = (((float)((double)((ts4_s64)(int)(int)(((t8 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 48) = (((float)((double)((ts4_s64)(int)(int)(((t5 * pf4) + t9))))) * (t11 / pf4));
    return;
}
