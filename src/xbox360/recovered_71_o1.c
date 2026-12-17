/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
void __debugbreak(void);
#ifdef _MSC_VER
#pragma intrinsic(__debugbreak)
#endif

extern char __imp_KeDebugMonitorData[];
extern char lbl_880FB3B8[];
extern char lbl_880FB3C8[];
extern char lbl_880FB418[];
extern char lbl_880FB4F8[];
extern char lbl_88D45B74[];
ts4_word DbgPrint();
ts4_word fn_882A6C70();
#ifndef _MSC_VER
#define memset ts4_host_memset
#endif
void *memset(void *, int, unsigned int);
ts4_word ts4_copy_bytes();

/* Swing_DLL.xex 0x882A7070: if_addr lbl_880FB3C8, DbgPrint, u32@0x3548, fn_882A6C70, u32@0x3548, u32@lbl_88D45B74 */
ts4_word fn_882A7070(int a0)
{
    ts4_word h3;
    ts4_word h4;
    int h2;
    ts4_word h1;
    ts4_word p19;
    int t8;
    ts4_word p20;
    ts4_word loc50[61];
    ts4_word t15;
    int t17;

    (void)t17;
    DbgPrint((ts4_word)(ts4_word)lbl_880FB3C8);
    h4 = (ts4_word)((char *)(ts4_word)(a0) + 10941);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 13640);
    fn_882A6C70((ts4_word)a0, (ts4_word)(*(ts4_word *)h1));
    if ((ts4_word)(*(ts4_word *)h1) != 0) {
        t8 = *(ts4_word *)lbl_88D45B74;
        if (t8) {
            p19 = (ts4_word)0;
        } else {
            h2 = *(ts4_word *)(10908 + (char *)(ts4_word)(a0));
            h3 = *(ts4_word *)(10896 + (char *)(ts4_word)(a0));
            *(unsigned char *)h4 = (unsigned char)(((((*(unsigned char *)h4)))) | 3);
            *(ts4_word *)(0 + (char *)(ts4_word)(h3)) = (ts4_word)(-2 + h2);
            *(unsigned char *)((char *)loc50 + 0) = (unsigned char)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 11012) = (ts4_word)0;
            memset((char *)loc50 + 1, 0, 255);
            ts4_copy_bytes((ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)lbl_880FB3B8, (ts4_word)256);
            t15 = *(ts4_word *)((char *)(ts4_word)((((((*(ts4_word *)__imp_KeDebugMonitorData)))))) + 0);
            if (t15) {
                t17 = ((ts4_word (*)(ts4_word, ts4_word))(((*(ts4_word *)((char *)(ts4_word)(t15) + 24)))))((ts4_word)84, (ts4_word)(ts4_word)&loc50[0]);
            }
            p19 = (ts4_word)1;
        }
        p20 = (ts4_word)p19;
    } else {
        DbgPrint((ts4_word)(ts4_word)lbl_880FB418);
        DbgPrint((ts4_word)(ts4_word)lbl_880FB4F8);
        __debugbreak();
        p20 = (ts4_word)1;
    }
    return p20;
}
