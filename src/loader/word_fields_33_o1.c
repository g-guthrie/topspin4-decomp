/* Loader bitfield operations and message loops. Packed fields use 32-bit Xbox words. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8352F7B8[];
ts4_word fn_830FFA30();
ts4_word fn_830FFB68();
ts4_word fn_8311B000();
ts4_word fn_83126060();
ts4_word fn_83126118();
void ts4_set_u32_off4_8311AFF0();

/* Loader_DLL.xex 0x830B0BA8: get u32@0xc, u32@0x10, u32@0x10 */
void fn_830B0BA8(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 16)) & 0xfffffffc) | (((((((((unsigned int)t1 >> 1) & 0x7ff00000) | (((((unsigned int)t1 >> 1) & 0x7ffff) | (t1 & 0xfff80000)) & 0x800fffff)) >> 19) & 0xfff) & (((a1) >> 2) + -1)) + (a1 & ~(((a1) >> 2) + -1))) & 0x3));
    return;
}

/* Loader_DLL.xex 0x830C7F18: get u32@0x0 */
ts4_word fn_830C7F18(ts4_word a0)
{
    return (((1 << (a0 & 0x1f)) & (*(ts4_word *)((char *)(ts4_word)((((unsigned int)a0 >> 3) & 0x1ffffffc)) + 0))) != 0);
}

/* Loader_DLL.xex 0x830D7D08: get u32@0x8, u32@0x0, u32@0x4, u32@0x8, u32@0xc */
void fn_830D7D08(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)((((unsigned int)(((((a1) >> 20) + 512) & 0x1000) + (a1 & 0x1ffffffc)) >> 2) & 0x3fffffff) | ((1073741824) & 0xc0000000));
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(1258291200);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)((((((((((unsigned int)a3 << 3) & 0x8) | (19200 & 0xfffffff7)) | (a4 & 0x7)) << 8) | (a5 & 0x3f)) << 8) | (t1 & 49400)) | (a6 & 0x7));
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)(((((unsigned int)75 << 24) | ((unsigned int)75 >> 8)) & 0xff800000) | (a2 & 0x7fffff));
    return;
}

/* Loader_DLL.xex 0x83126060: loop_call_seq u32@0xe4, ts4_set_u32_off4_8311AFF0, u32@0xf0, u32@0x18, u32@0x0, u32@lbl_8352F7B8 */
ts4_word fn_83126060(ts4_word a0, int a1)
{
    ts4_word lv6;
    ts4_word p14;
    ts4_word lv18;
    ts4_word p21;
    ts4_word t1;
    ts4_word t4;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 228);
    if ((ts4_word)t1 != 0) {
        ts4_set_u32_off4_8311AFF0((ts4_word)t1);
    }
    if ((int)a1 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 240);
        if ((ts4_word)(t4 & 0x8) != 8 && (ts4_word)(t4 & 0x80) != 128) {
            lv6 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24));
            while ((ts4_word)lv6 != 0) {
                t7 = *(ts4_word *)((char *)(ts4_word)(lv6) + 0);
                t8 = *(ts4_word *)lbl_8352F7B8;
                t9 = fn_830FFB68((ts4_word)t7);
                t10 = fn_830FFA30((ts4_word)t9, (ts4_word)t8);
                if ((int)t10 == 0) {
                    ((ts4_word (*)())fn_83126060)((ts4_word)lv6, (ts4_word)1);
                }
                p14 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv6) + 32));
                lv6 = p14;
            }
            lv18 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 44));
            while ((ts4_word)lv18 != 0) {
                ((ts4_word (*)())fn_83126060)((ts4_word)lv18, (ts4_word)1);
                p21 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv18) + 32));
                lv18 = p21;
            }
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x83126118: loop_call_seq u32@0xe4, u32@0xf0, fn_8311B000, u32@0xf0, u32@0x18, u32@0x0 */
ts4_word fn_83126118(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, int a5)
{
    ts4_word lv7;
    ts4_word p15;
    ts4_word lv19;
    ts4_word p22;
    ts4_word t1;
    ts4_word t5;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    int t11;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 228);
    if ((ts4_word)t1 != 0 && (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 240)) & 0x2000) != 8192) {
        fn_8311B000((ts4_word)t1, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)1);
    }
    if ((int)a5 != 0) {
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 240);
        if ((ts4_word)(t5 & 0x8) != 8 && (ts4_word)(t5 & 0x80) != 128) {
            lv7 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24));
            while ((ts4_word)lv7 != 0) {
                t8 = *(ts4_word *)((char *)(ts4_word)(lv7) + 0);
                t9 = *(ts4_word *)lbl_8352F7B8;
                t10 = fn_830FFB68((ts4_word)t8);
                t11 = fn_830FFA30((ts4_word)t10, (ts4_word)t9);
                if ((int)t11 == 0) {
                    ((ts4_word (*)())fn_83126118)((ts4_word)lv7, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)1);
                }
                p15 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv7) + 32));
                lv7 = p15;
            }
            lv19 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 44));
            while ((ts4_word)lv19 != 0) {
                ((ts4_word (*)())fn_83126118)((ts4_word)lv19, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)1);
                p22 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv19) + 32));
                lv19 = p22;
            }
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x83423740: get u32@0x0, u32@0x0 */
void fn_83423740(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(((((((unsigned int)t1 >> 16) & 0xffff) | (t1 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t1 << 16) & 0xffff0000) | (t1 & 0xffff)) << 8) & 0xffff0000));
    return;
}

/* Loader_DLL.xex 0x83423768: get u16@0x0, u16@0x0, u32@0x2, u32@0x2, u16@0x6, u16@0x6 */
void fn_83423768(ts4_word a0, ts4_word a1)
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

/* Loader_DLL.xex 0x834237F0: get u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
void fn_834237F0(ts4_word a0, ts4_word a1)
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

/* Loader_DLL.xex 0x83423960: get u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
void fn_83423960(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(((((((unsigned int)t1 >> 16) & 0xffff) | (t1 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t1 << 16) & 0xffff0000) | (t1 & 0xffff)) << 8) & 0xffff0000));
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(((((((unsigned int)t2 >> 16) & 0xffff) | (t2 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t2 << 16) & 0xffff0000) | (t2 & 0xffff)) << 8) & 0xffff0000));
    t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(((((((unsigned int)t3 >> 16) & 0xffff) | (t3 & 0xffff0000)) >> 8) & 0xffff) | ((((((unsigned int)t3 << 16) & 0xffff0000) | (t3 & 0xffff)) << 8) & 0xffff0000));
    return;
}

/* Loader_DLL.xex 0x83427768: get u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
void fn_83427768(ts4_word a0, ts4_word a1)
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
