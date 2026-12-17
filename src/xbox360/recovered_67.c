/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

/* Swing_DLL.xex 0x8846A5A8: if_get u32@0x0, u32@0x20, vcall, u32@0x8, u32@0x4, vcall */
void fn_8846A5A8(int a0, int a1, ts4_word a2)
{
    ts4_word h4;
    ts4_word t1238;
    ts4_word t1138;
    ts4_word t1038;
    ts4_word t938;
    ts4_word h3;
    int t838;
    int h2;
    ts4_word loc50[2];
    signed char t7;
    ts4_word h1;
    signed char t30;
    unsigned char t35;
    unsigned char t14;
    signed char t18;
    unsigned char t19;
    int t17;

    (void)t17;
    h4 = (ts4_word)(0 + (char *)(ts4_word)(a0));
    t838 = (*(ts4_word *)h4);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((t838)) + 32))))((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0, (ts4_word)a1);
    h1 = (ts4_word)(24 + (char *)(ts4_word)(a1));
    t1038 = (*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    t1138 = (*(ts4_word *)(4 + (char *)(ts4_word)(t1038)));
    t7 = *(unsigned char *)((char *)(ts4_word)((((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))(t1138))((ts4_word)((ts4_word)loc50 + 3), (ts4_word)(8 + a2), (ts4_word)(a0 + 16), (ts4_word)a1))) + 0);
    h3 = (ts4_word)((char *)(ts4_word)(a1) + 16);
    h2 = (ts4_word)(*(unsigned char *)((char *)loc50 + 0));
    if (t7) {
        if (0 == (ts4_word)h2) {
            ((ts4_word (*)(ts4_word, ts4_word))(((*(ts4_word *)((char *)(ts4_word)((((*(ts4_word *)h4)))) + 28)))))((ts4_word)a0, (ts4_word)a1);
        }
        if ((ts4_word)(*(unsigned char *)h1) == 2) {
            t30 = *(unsigned char *)h3;
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)(a1 + (char *)(ts4_word)(((signed char)t30))))) + 32))))((ts4_word)((ts4_word)loc50 + 1), (ts4_word)(((signed char)t30) + a1), (ts4_word)(a0 + 16));
            if ((ts4_word)(*(volatile unsigned char *)(1 + (char *)loc50)) == 0) {
                t35 = *(unsigned char *)h3;
                t1238 = (*(ts4_word *)(((signed char)t35) + (char *)(ts4_word)(a1)));
                ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)(28 + (char *)(ts4_word)(t1238)))))((ts4_word)(a1 + ((signed char)t35)), (ts4_word)(a0 + 16));
            }
        }
    } else {
        if ((ts4_word)h2 != 0) {
            t938 = (*(ts4_word *)(36 + (char *)(ts4_word)((*(ts4_word *)h4))));
            ((ts4_word (*)(ts4_word, ts4_word))(t938))((ts4_word)a0, (ts4_word)a1);
        }
        if ((ts4_word)(*(unsigned char *)h1) == 2) {
            t14 = *(volatile unsigned char *)h3;
            t17 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)(a1 + (char *)(ts4_word)(((signed char)t14))))) + 32))))((ts4_word)((ts4_word)loc50 + 2), (ts4_word)(((signed char)t14) + a1), (ts4_word)(a0 + 16));
            t18 = *(unsigned char *)((char *)loc50 + 2);
            if (t18) {
                t19 = *(unsigned char *)h3;
                ((ts4_word (*)(ts4_word, ts4_word))((((*(ts4_word *)((char *)(ts4_word)(((*(ts4_word *)(a1 + (char *)(ts4_word)(((signed char)t19)))))) + 36))))))((ts4_word)(((signed char)t19) + a1), (ts4_word)(a0 + 16));
            }
        }
    }
    return;
}
