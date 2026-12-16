/* Swing packed-field operations, circular traversal and record initialization. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

#ifndef _MSC_VER
#define memset ts4_host_memset
#endif
void *memset(void *, int, unsigned int);

/* Swing_DLL.xex 0x882C7DE8: get u16@0x0, u16@0x0, u32@0x2, u32@0x2, u16@0x6, u16@0x6 */
void fn_882C7DE8(ts4_word a0, ts4_word a1)
{
    unsigned short t1;
    ts4_word t2;
    unsigned short t3;
    unsigned short t4;
    ts4_word t5;

    t1 = *(unsigned short *)((char *)(ts4_word)(a1) + 0);
    *(unsigned short *)((char *)(ts4_word)(a0) + 0) = (unsigned short)(((t1 & 0xff) << 8) | ((t1) >> 8));
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 2);
    *(ts4_word *)((char *)(ts4_word)(a0) + 2) = (ts4_word)(((((((unsigned int)t2 >> 16) & 0xffff) | (t2 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t2 << 16) & 0xffff0000) | (t2 & 0xffff)) << 8) & 0xffff0000));
    t3 = *(unsigned short *)((char *)(ts4_word)(a1) + 6);
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)(((t3 & 0xff) << 8) | ((t3) >> 8));
    t4 = *(unsigned short *)((char *)(ts4_word)(a1) + 8);
    *(unsigned short *)((char *)(ts4_word)(a0) + 8) = (unsigned short)(((t4 & 0xff) << 8) | ((t4) >> 8));
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 10);
    *(ts4_word *)((char *)(ts4_word)(a0) + 10) = (ts4_word)(((((((unsigned int)t5 >> 16) & 0xffff) | (t5 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t5 << 16) & 0xffff0000) | (t5 & 0xffff)) << 8) & 0xffff0000));
    return;
}

/* Swing_DLL.xex 0x882C7E70: get u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
void fn_882C7E70(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    unsigned short t4;
    unsigned short t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(((((((unsigned int)t1 >> 16) & 0xffff) | (t1 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t1 << 16) & 0xffff0000) | (t1 & 0xffff)) << 8) & 0xffff0000));
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(((((((unsigned int)t2 >> 16) & 0xffff) | (t2 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t2 << 16) & 0xffff0000) | (t2 & 0xffff)) << 8) & 0xffff0000));
    t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(((((((unsigned int)t3 >> 16) & 0xffff) | (t3 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t3 << 16) & 0xffff0000) | (t3 & 0xffff)) << 8) & 0xffff0000));
    t4 = *(unsigned short *)((char *)(ts4_word)(a1) + 12);
    *(unsigned short *)((char *)(ts4_word)(a0) + 12) = (unsigned short)(((t4 & 0xff) << 8) | ((t4) >> 8));
    t5 = *(unsigned short *)((char *)(ts4_word)(a1) + 14);
    *(unsigned short *)((char *)(ts4_word)(a0) + 14) = (unsigned short)(((t5 & 0xff) << 8) | ((t5) >> 8));
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(((((((unsigned int)t6 >> 16) & 0xffff) | (t6 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t6 << 16) & 0xffff0000) | (t6 & 0xffff)) << 8) & 0xffff0000));
    t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 20);
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(((((((unsigned int)t7 >> 16) & 0xffff) | (t7 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t7 << 16) & 0xffff0000) | (t7 & 0xffff)) << 8) & 0xffff0000));
    t8 = *(ts4_word *)((char *)(ts4_word)(a1) + 24);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(((((((unsigned int)t8 >> 16) & 0xffff) | (t8 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t8 << 16) & 0xffff0000) | (t8 & 0xffff)) << 8) & 0xffff0000));
    t9 = *(ts4_word *)((char *)(ts4_word)(a1) + 28);
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(((((((unsigned int)t9 >> 16) & 0xffff) | (t9 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t9 << 16) & 0xffff0000) | (t9 & 0xffff)) << 8) & 0xffff0000));
    t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 32);
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(((((((unsigned int)t10 >> 16) & 0xffff) | (t10 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t10 << 16) & 0xffff0000) | (t10 & 0xffff)) << 8) & 0xffff0000));
    t11 = *(ts4_word *)((char *)(ts4_word)(a1) + 36);
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)(((((((unsigned int)t11 >> 16) & 0xffff) | (t11 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t11 << 16) & 0xffff0000) | (t11 & 0xffff)) << 8) & 0xffff0000));
    return;
}

/* Swing_DLL.xex 0x882CBD78: get u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
void fn_882CBD78(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(((((((unsigned int)t1 >> 16) & 0xffff) | (t1 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t1 << 16) & 0xffff0000) | (t1 & 0xffff)) << 8) & 0xffff0000));
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(((((((unsigned int)t2 >> 16) & 0xffff) | (t2 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t2 << 16) & 0xffff0000) | (t2 & 0xffff)) << 8) & 0xffff0000));
    t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(((((((unsigned int)t3 >> 16) & 0xffff) | (t3 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t3 << 16) & 0xffff0000) | (t3 & 0xffff)) << 8) & 0xffff0000));
    t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 12);
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)(((((((unsigned int)t4 >> 16) & 0xffff) | (t4 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t4 << 16) & 0xffff0000) | (t4 & 0xffff)) << 8) & 0xffff0000));
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(((((((unsigned int)t5 >> 16) & 0xffff) | (t5 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t5 << 16) & 0xffff0000) | (t5 & 0xffff)) << 8) & 0xffff0000));
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 20);
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(((((((unsigned int)t6 >> 16) & 0xffff) | (t6 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t6 << 16) & 0xffff0000) | (t6 & 0xffff)) << 8) & 0xffff0000));
    t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 24);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(((((((unsigned int)t7 >> 16) & 0xffff) | (t7 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t7 << 16) & 0xffff0000) | (t7 & 0xffff)) << 8) & 0xffff0000));
    t8 = *(ts4_word *)((char *)(ts4_word)(a1) + 28);
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(((((((unsigned int)t8 >> 16) & 0xffff) | (t8 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t8 << 16) & 0xffff0000) | (t8 & 0xffff)) << 8) & 0xffff0000));
    return;
}

/* Swing_DLL.xex 0x883E4EC8: loop_get u32@0x8, u32@0x14, u32@0xc, vcall, u32@0x8 */
ts4_word fn_883E4EC8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word lv6;
    ts4_word p9;
    ts4_word p12;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t8;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        t4 = ((ts4_word (*)(ts4_word))(t2))((ts4_word)a1);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        lv6 = (ts4_word)(t4 % t3);
        do {
            t8 = *(ts4_word *)((char *)(ts4_word)((lv6 << 2)) + t5);
            if ((ts4_word)t8 == 0) {
                *(ts4_word *)((char *)(ts4_word)((lv6 << 2)) + t5) = (ts4_word)a2;
                return 0;
            }
            p9 = (ts4_word)((lv6 + 1) % t3);
            lv6 = p9;
        } while ((ts4_word)p9 != (ts4_word)(t4 % t3));
        p12 = (ts4_word)33;
    } else {
        p12 = (ts4_word)33;
    }
    return p12;
}

/* Swing_DLL.xex 0x885DD438: call_seq memset, u32@0x8, u32@0x8 */
ts4_word fn_885DD438(ts4_word a0, ts4_word a1)
{
    memset((void *)a0, 0, 44);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(((((unsigned int)a1 << 7) & 0x3f80) | ((4194304) & 0xffffc07f)) | ((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) & 0xffffc07f));
    return a0;
}
