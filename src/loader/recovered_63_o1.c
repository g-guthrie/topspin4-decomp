/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

/* Loader_DLL.xex 0x83183BE0: if_get u32@0x4, u32@0x24, u32@0x0, u32@0x0, vcall, u32@0x20 */
void fn_83183BE0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word h2;
    ts4_word t111;
    int t1;
    ts4_word h1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;

    (void)a1;
    (void)a3;
    h1 = (ts4_word)((char *)(ts4_word)(a2) + 4);
    t1 = *(ts4_word *)h1;
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 36);
    if (1 == (int)t1) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
        t2 = *(ts4_word *)h2;
        t4 = *(ts4_word *)((char *)(ts4_word)(a4) + 0);
        t5 = ((ts4_word (*)(ts4_word, ts4_word))(t2))((ts4_word)-1, (ts4_word)1);
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t6))((ts4_word)t4, (ts4_word)t3, (ts4_word)((int)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 8)) * (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 40))));
        t111 = (*(ts4_word *)h2);
        ((ts4_word (*)(ts4_word, ts4_word))(t111))((ts4_word)t5, (ts4_word)1);
    }
    *(ts4_word *)((char *)(ts4_word)(a4) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a2) + 8));
    *(ts4_word *)((char *)(ts4_word)(a4) + 4) = (ts4_word)(*(ts4_word *)h1);
    return;
}
