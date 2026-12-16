/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8321EB08();

/* Loader_DLL.xex 0x83221098: loop_call_seq fn_8321EB08, u32@0x170, u32@0x144, u32@0x148, u32@0x174, u32@0x0 */
ts4_word fn_83221098(ts4_word a0)
{
    int c2;
    ts4_word lv3;
    ts4_word p4;
    ts4_word t1;

    t1 = fn_8321EB08((ts4_word)a0);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 368) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 324) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 328) = (ts4_word)0;
    c2 = (ts4_word)9;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 372) = (ts4_word)0;
    lv3 = (ts4_word)(a0 + 284);
    do {
        *(volatile ts4_word *)((char *)(ts4_word)((lv3 + 4)) + 0) = (ts4_word)0;
        p4 = (ts4_word)(lv3 + 4);
        lv3 = p4;
    } while (--c2 != 0);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 332) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 336) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 340) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 344) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 348) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 352) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 356) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 360) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 364) = (ts4_word)0;
    return t1;
}
