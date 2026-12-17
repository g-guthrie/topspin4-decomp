/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_834E9458();
ts4_word fn_834E9578();
void ts4l_blit_planes_83318EA8();

/* Loader_DLL.xex 0x832A18E0: if_call_seq u32@0xf6c, u32@0xf6c, u32@0x110, fn_834E9458, u32@0xe0, u32@0xec8 */
ts4_word fn_832A18E0(ts4_word a0)
{
    ts4_word t918;
    ts4_word t818;
    ts4_word t618;
    ts4_word t518;
    ts4_word t718;
    ts4_word t418;
    ts4_word t318;
    ts4_word h6;
    ts4_word h5;
    ts4_word h3;
    ts4_word h4;
    ts4_word h1;
    ts4_word h2;
    int t5;
    int t2;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t12;
    ts4_word t11;
    int t13;
    ts4_word t14;
    int t15;

    h1 = (ts4_word)(a0 + 15984);
    h2 = (ts4_word)(224 + (char *)(ts4_word)(a0));
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 220);
    h5 = (ts4_word)(3780 + (char *)(ts4_word)(a0));
    h4 = (ts4_word)((char *)(ts4_word)(a0) + 3784);
    h6 = (ts4_word)(3776 + (char *)(ts4_word)(a0));
    if (h1) {
        t2 = *(volatile ts4_word *)(3948 + (char *)(ts4_word)(a0));
        if (t2) {
            t918 = (*(ts4_word *)(272 + (char *)(ts4_word)(a0)));
            t518 = t918;
            t418 = t518;
            fn_834E9458((ts4_word)h1, (ts4_word)(t418));
            t5 = *(volatile ts4_word *)h2;
            t6 = *(volatile ts4_word *)h4;
            t7 = *(volatile ts4_word *)h5;
            t9 = *(ts4_word *)h6;
            t8 = *(volatile ts4_word *)h3;
            fn_834E9578((ts4_word)a0, (ts4_word)(t8 + t9), (ts4_word)(t7 + t5), (ts4_word)(t6 + t5), (ts4_word)0, (ts4_word)t7, (ts4_word)t9, (ts4_word)t8);
            t11 = *(volatile ts4_word *)h2;
            t12 = *(volatile ts4_word *)h4;
            t13 = *(volatile ts4_word *)h5;
            t15 = *(ts4_word *)h6;
            t14 = *(volatile ts4_word *)h3;
            fn_834E9578((ts4_word)a0, (ts4_word)(t14 + t15), (ts4_word)(t13 + t11), (ts4_word)(t11 + t12), (ts4_word)1, (ts4_word)t13, (ts4_word)t15, (ts4_word)t14);
            t818 = ((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 20688)));
            t718 = t818;
            t618 = t718;
            t318 = t618;
            ts4l_blit_planes_83318EA8((ts4_word)a0, (ts4_word)((t318)));
        }
        return 0;
    }
    return -9;
}
