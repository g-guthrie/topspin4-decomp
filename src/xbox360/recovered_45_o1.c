/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

/* Swing_DLL.xex 0x8838B248: if_get  */
void fn_8838B248(ts4_word a0, ts4_word a1, ts4_word a2)
{
    float pf3;
    float pf6;
    float pf9;
    float pf12;
    float pf15;
    float t1;
    float t2;
    float t4;
    float t5;
    float t7;
    float t8;
    float t10;
    float t11;
    float t13;
    float t14;
    float t16;
    float t17;

    t1 = *(volatile float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile float *)((char *)(ts4_word)(a0) + 0);
    pf3 = t1;
    if (t2 < t1) {
        pf3 = t2;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 0) = pf3;
    t4 = *(volatile float *)((char *)(ts4_word)(a1) + 4);
    t5 = *(volatile float *)((char *)(ts4_word)(a0) + 4);
    pf6 = t4;
    if (t5 > t4) {
        pf6 = t5;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 4) = pf6;
    t7 = *(volatile float *)((char *)(ts4_word)(a1) + 8);
    t8 = *(volatile float *)((char *)(ts4_word)(a0) + 8);
    pf9 = t7;
    if (t8 < t7) {
        pf9 = t8;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 8) = pf9;
    t10 = *(volatile float *)((char *)(ts4_word)(a1) + 12);
    t11 = *(volatile float *)((char *)(ts4_word)(a0) + 12);
    pf12 = t10;
    if (t11 > t10) {
        pf12 = t11;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 12) = pf12;
    t13 = *(volatile float *)((char *)(ts4_word)(a1) + 16);
    t14 = *(volatile float *)((char *)(ts4_word)(a0) + 16);
    pf15 = t13;
    if (t14 < t13) {
        pf15 = t14;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 16) = pf15;
    t16 = *(volatile float *)((char *)(ts4_word)(a1) + 20);
    t17 = *(volatile float *)((char *)(ts4_word)(a0) + 20);
    if (t17 > t16) {
        *(volatile float *)((char *)(ts4_word)(a2) + 20) = t17;
        return;
    }
    *(volatile float *)((char *)(ts4_word)(a2) + 20) = t16;
    return;
}
