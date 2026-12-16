/* Loader packed component and range operations. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_834D09B0();

/* Loader_DLL.xex 0x8330FEE0: if_get u32@0x10, u32@0x894, u32@0x898, fn_834D09B0 */
ts4_word fn_8330FEE0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a2) + 16);
    t3 = *(volatile ts4_word *)(2200 + (char *)(ts4_word)(a0));
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 2196);
    if ((ts4_word)((((((t2 - (((unsigned int)a1 << 1) & 0x10000)) + (t1 << 4)) + a1) | ((t3 - (t1 << 4)) - a1)) & 0xffff8000) & 0x8000ffff) != 0) {
        return fn_834D09B0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
    }
    return a1;
}
