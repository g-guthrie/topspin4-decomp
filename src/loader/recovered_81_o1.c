/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_83086AD8[];

/* Loader_DLL.xex 0x830DFFE8: loop_addr lbl_83086AD8, u32@0x0 */
float fn_830DFFE8(int a0)
{
    float t405;
    float t205;
    float t305;
    float lf4;
    ts4_word lv3;
    float pf7;
    ts4_word c1;
    ts4_word p6;
    ts4_word t5;

    lv3 = (ts4_word)(-8 + a0);
    c1 = (ts4_word)64;
    t405 = (*(float *)(16 + (char *)(ts4_word)((ts4_word)lbl_83086AD8)));
    t305 = t405;
    t205 = t305;
    lf4 = (((((((((t205)))))))));
    do {
        p6 = (ts4_word)(lv3 + 12);
        t5 = *(ts4_word *)(0 + (char *)(ts4_word)((lv3 + 12)));
        pf7 = (((float)((double)((ts4_s64)t5))) + lf4);
        lv3 = p6;
        lf4 = pf7;
    } while (--c1 != 0);
    return (lf4 * ((0.015625f)));
}
