/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88082BD8[];
extern char lbl_88CACF08[];
ts4_word KeTlsGetValue();
ts4_word fn_8841A510();
ts4_word fn_884677B0();
void ts4_set_u16_off2_88468338();

/* Swing_DLL.xex 0x8845EF10: if_call_seq u32@0x0, fn_884677B0, u32@0x0, fn_884677B0, u32@lbl_88CACF08, KeTlsGetValue */
ts4_word fn_8845EF10(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p13;
    ts4_word p14;
    ts4_word t1;
    float t2;
    float t3;
    float t4;
    float t7;
    ts4_word t10;
    ts4_word t11;
    ts4_word t8;
    ts4_word t5;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(float *)((char *)(ts4_word)(a2) + 4);
    t3 = *(float *)((char *)(ts4_word)(t1) + 44);
    t4 = (1.9989999532699585f);
    if (t2 < (t3 * t4)) {
        t7 = *(float *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 0))) + 44);
        if (t2 < (t7 * t4)) {
            t10 = KeTlsGetValue((ts4_word)(*(volatile ts4_word *)lbl_88CACF08));
            t11 = fn_8841A510((ts4_word)t10, (ts4_word)80, (ts4_word)31);
            *(unsigned short *)((char *)(ts4_word)(t11) + 4) = (unsigned short)80;
            *(ts4_word *)((char *)(ts4_word)(t11) + 8) = (ts4_word)a3;
            *(unsigned short *)((char *)(ts4_word)(t11) + 6) = (unsigned short)1;
            *(ts4_word *)((char *)(ts4_word)(t11) + 0) = (ts4_word)(ts4_word)lbl_88082BD8;
            ts4_set_u16_off2_88468338((ts4_word)(t11 + 16));
            p13 = (ts4_word)t11;
        } else {
            t8 = fn_884677B0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
            p13 = (ts4_word)t8;
        }
        p14 = (ts4_word)p13;
    } else {
        t5 = fn_884677B0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
        p14 = (ts4_word)t5;
    }
    return p14;
}
