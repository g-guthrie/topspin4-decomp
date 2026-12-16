/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_83085E40[];
extern char lbl_83085E78[];
ts4_word fn_8340CEF0();
ts4_word fn_8340D1C8();
ts4_word ts4l_phys_alloc_8340CF90();

/* Loader_DLL.xex 0x8348BBD8: if_call_seq lbl_83085E40, u8@0x10, u32@0x0, u32@0x4, fn_8340D1C8, u32@0x8 */
ts4_word fn_8348BBD8(ts4_word a0, ts4_word a1)
{
    ts4_word h3;
    ts4_word t405;
    ts4_word t305;
    ts4_word h2;
    ts4_word t205;
    ts4_word t105;
    ts4_word h1;
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;

    (void)h3;
    (void)h2;
    *(unsigned char *)((char *)(ts4_word)(a0) + 16) = (unsigned char)0;
    *(volatile ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_83085E40;
    *(volatile ts4_word *)(4 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    t1 = fn_8340D1C8((ts4_word)0, (ts4_word)0, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    t2 = fn_8340CEF0((ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)t2;
    *(ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_83085E78;
    *(unsigned char *)((char *)(ts4_word)(a0) + 52) = (unsigned char)1;
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 28);
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 32);
    if (!((ts4_word)a1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a1) + 4)) != 0)) {
        *(ts4_word *)h3 = (ts4_word)0;
        *(ts4_word *)h2 = (ts4_word)0;
    } else {
        t405 = (*(ts4_word *)(8 + (char *)(ts4_word)(a1)));
        t5 = ts4l_phys_alloc_8340CF90((ts4_word)t405, (ts4_word)-1, (ts4_word)4096, (ts4_word)4);
        h1 = *(ts4_word *)(24 + (char *)(ts4_word)(a0));
        *(ts4_word *)h2 = (ts4_word)t5;
        t305 = (*(ts4_word *)((char *)(ts4_word)(h1) + 8));
        t205 = t305;
        t105 = t205;
        *(ts4_word *)h3 = (ts4_word)t105;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
    *(ts4_word *)(44 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)(40 + (char *)(ts4_word)(a0)) = (ts4_word)-1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)-1;
    return a0;
}
