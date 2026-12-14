/* Reset device records during title termination. The caller uses the
   unchanged input pointer in r3. The only emitted instructions are the
   Xenon lwsync and sync memory barriers. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
void __emit(unsigned int opcode);
#ifdef _MSC_VER
#pragma intrinsic(__emit)
#endif


/* Loader_DLL.xex 0x830CABE0: loop_get u32@0x5e90, u32@0x5e8c, u32@0x5e90, u64@0x220, u32@0x5ea8, u32@0x5eb0 */
ts4_word fn_830CABE0(ts4_word a0)
{
    ts4_word t122;
    ts4_word c6;
    ts4_word lv7;
    ts4_word p12;
    ts4_word lv8;
    ts4_word p13;
    ts4_word c14;
    ts4_word lv15;
    ts4_word p17;
    ts4_word c23;
    ts4_word lv24;
    ts4_word p26;
    ts4_word t1;
    ts4_word t5;
    ts4_word t9;
    ts4_word t10;
    ts4_u64 t22;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 24208);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 24204) = (ts4_word)1;
        __emit(0x7C2004AC);
        *(ts4_u64 *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 24208))) + 544) = (ts4_u64)-1;
    }
    t5 = *(ts4_word *)(24232 + (char *)(ts4_word)(a0));
    if ((ts4_word)t5 != 0) {
        c6 = (ts4_word)63;
        lv7 = (ts4_word)0;
        lv8 = (ts4_word)0;
        do {
            t9 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24240);
            t10 = *(ts4_word *)(24232 + (char *)(ts4_word)(a0));
            *(ts4_word *)((char *)(ts4_word)(t10) + lv7) = (ts4_word)(4096 | ((((int)(*(ts4_word *)((char *)(ts4_word)((t9 + lv8)) + 4)) * (int)(196608)) + 65536) | 3221225472));
            p12 = (ts4_word)(lv7 + 128);
            p13 = (ts4_word)(lv8 + 20);
            lv7 = p12;
            lv8 = p13;
        } while (0 != --c6);
        __emit(0x7C0004AC);
        lv15 = (ts4_word)0;
        c14 = (ts4_word)63;
        do {
            *(volatile ts4_word *)((char *)(ts4_word)((lv15 + (*(ts4_word *)(24232 + (char *)(ts4_word)(a0))))) + 108) = (ts4_word)-1;
            p17 = (ts4_word)(128 + lv15);
            lv15 = p17;
        } while (--c14 != 0);
        __emit(0x7C0004AC);
    }
    t22 = *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 24248);
    if ((ts4_u64)0 == (ts4_u64)t22) {
        return a0;
    }
    __emit(0x7C0004AC);
    c23 = (ts4_word)64;
    lv24 = (ts4_word)0;
    do {
        t122 = (*(ts4_word *)((char *)(ts4_word)(a0) + 24256));
        *(ts4_word *)(t122 + (char *)(ts4_word)(lv24)) = (ts4_word)-1;
        p26 = (ts4_word)(4 + lv24);
        lv24 = p26;
    } while (--c23 != 0);
    __emit(0x7C0004AC);
    return a0;
}
