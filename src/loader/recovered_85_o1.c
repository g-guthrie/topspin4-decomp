/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830009F8[];
ts4_word fn_83120540();
ts4_word fn_83158898();

/* Loader_DLL.xex 0x8312ADC8: if_call_seq u32@0x5c, u32@0x58, u32@0x78, fn_83120540, u32@0x80, u32@0x78 */
ts4_word fn_8312ADC8(ts4_word a0, ts4_word a1)
{
    ts4_word p12;
    ts4_word loc60[4];
    ts4_word t1;
    float t5;
    ts4_word t6;
    ts4_word t7;
    float t8;
    ts4_word t9;
    ts4_word t11;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 92);
    p12 = (ts4_word)a0;
    if (((ts4_word)t1 != 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 88)) != 0) && (ts4_word)a1 != 0) {
        fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 120)));
        t5 = *(float *)((char *)(ts4_word)(a0) + 196);
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 128);
        *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 96);
        t8 = (0.0f);
        *(float *)((char *)loc60 + 0) = t8;
        *(float *)((char *)loc60 + 4) = t8;
        t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 92);
        *(float *)((char *)loc60 + 8) = (*(float *)((char *)(ts4_word)(a0) + 192));
        *(float *)((char *)loc60 + 12) = t5;
        t11 = fn_83158898((ts4_word)a1, (ts4_word)t9, (ts4_word)-1, (ts4_word)t7, (ts4_word)t6, (ts4_word)1, (ts4_word)(ts4_word)&loc60[0], (ts4_word)(a0 + 124), (ts4_word)(a0 + 120));
        p12 = (ts4_word)t11;
    }
    return p12;
}
