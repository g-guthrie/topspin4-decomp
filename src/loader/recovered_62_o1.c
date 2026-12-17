/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8302A9F8[];
extern char lbl_8302A9FC[];
ts4_word fn_830FFB68();
ts4_word fn_83109390();
ts4_word fn_831B0938();
ts4_word fn_833E3A30();
void ts4_set_u32_off30_83227258();
void ts4l_msg_ctor_8313F448();
void ts4l_msg_ctor_8321BA18();
ts4_word ts4l_static_singleton_83107FC0();
ts4_word ts4l_static_singleton_83108028();
ts4_word ts4l_static_singleton_83108090();

/* Loader_DLL.xex 0x8310B8C8: call_seq u32@0x4, u32@0x8, ts4l_static_singleton_83107FC0, ts4l_static_singleton_83108028, ts4l_static_singleton_83108090 */
ts4_word fn_8310B8C8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    float t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t6;

    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 12) = t1;
    *(float *)((char *)(ts4_word)(a0) + 16) = t1;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(float *)((char *)(ts4_word)(a0) + 24) = t1;
    *(float *)((char *)(ts4_word)(a0) + 28) = t1;
    *(float *)((char *)(ts4_word)(a0) + 32) = t1;
    t2 = ts4l_static_singleton_83107FC0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6);
    *(float *)((char *)(ts4_word)(a0) + 36) = (*(float *)((char *)(ts4_word)(t2) + 4));
    t4 = ts4l_static_singleton_83108028((ts4_word)t2);
    *(float *)((char *)(ts4_word)(a0) + 40) = (*(float *)((char *)(ts4_word)(t4) + 4));
    t6 = ts4l_static_singleton_83108090((ts4_word)t4);
    *(float *)((char *)(ts4_word)(a0) + 44) = (*(float *)((char *)(ts4_word)(t6) + 4));
    return a0;
}

/* Loader_DLL.xex 0x8313F860: if_call_seq ts4l_msg_ctor_8313F448, fn_830FFB68, fn_83109390 */
float fn_8313F860(ts4_word a0)
{
    float pf6;
    float pf7;
    ts4_word loc50[4];
    ts4_word loc60[6];
    float t1;
    ts4_word t3;
    int t4;

    t1 = (0.0f);
    pf7 = t1;
    if ((ts4_word)a0 != 0) {
        ts4l_msg_ctor_8313F448((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0]);
        t3 = fn_830FFB68((ts4_word)a0);
        t4 = fn_83109390((ts4_word)t3, (ts4_word)(ts4_word)&loc60[0]);
        pf6 = t1;
        if ((int)t4 >= 0) {
            pf6 = (*(float *)((char *)loc50 + 0));
        }
        pf7 = pf6;
    }
    return pf7;
}

/* Loader_DLL.xex 0x831448E8: set u32@0x0, u32@0x4, u32@0x18 */
void fn_831448E8(ts4_word a0)
{
    float t1;

    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    t1 = (0.0f);
    *(volatile float *)((char *)(ts4_word)(a0) + 8) = t1;
    *(volatile float *)((char *)(ts4_word)(a0) + 12) = t1;
    *(volatile float *)((char *)(ts4_word)(a0) + 16) = t1;
    *(volatile float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    return;
}

/* Loader_DLL.xex 0x831B2148: set u32@0x8 */
void fn_831B2148(ts4_word a0, ts4_word a1, float f1)
{
    float t1;

    *(float *)((char *)(ts4_word)(a0) + 12) = f1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a1;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 16) = t1;
    return;
}

/* Loader_DLL.xex 0x831B2168: set u32@0x8 */
void fn_831B2168(ts4_word a0, ts4_word a1, float f1, float f2, float f3)
{
    float t1;

    *(float *)((char *)(ts4_word)(a0) + 12) = f1;
    *(float *)((char *)(ts4_word)(a0) + 16) = f2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a1;
    *(float *)((char *)(ts4_word)(a0) + 20) = f3;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 24) = t1;
    return;
}

/* Loader_DLL.xex 0x831B2190: set u32@0x8 */
void fn_831B2190(ts4_word a0, ts4_word a1, float f1, float f2)
{
    float t1;

    *(float *)((char *)(ts4_word)(a0) + 12) = f1;
    *(float *)((char *)(ts4_word)(a0) + 16) = f2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a1;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    return;
}

/* Loader_DLL.xex 0x831B21B8: set u32@0x8 */
void fn_831B21B8(ts4_word a0, ts4_word a1, float f1)
{
    float t1;

    *(float *)((char *)(ts4_word)(a0) + 12) = f1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a1;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 16) = t1;
    return;
}

/* Loader_DLL.xex 0x831B21D8: set u32@0x8 */
void fn_831B21D8(ts4_word a0, ts4_word a1, float f1, float f2)
{
    float t1;

    *(float *)((char *)(ts4_word)(a0) + 12) = f1;
    *(float *)((char *)(ts4_word)(a0) + 16) = f2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a1;
    t1 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 0) = t1;
    *(float *)((char *)(ts4_word)(a0) + 4) = t1;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    return;
}

/* Loader_DLL.xex 0x831B2200: call_seq fn_831B0938 */
ts4_word fn_831B2200(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, float f1)
{
    float t1;
    float t2;

    *(float *)((char *)(ts4_word)(a0) + 0) = f1;
    t1 = (0.5f);
    t2 = (0.0f);
    *(float *)((char *)(ts4_word)(a0) + 4) = (f1 * t1);
    *(float *)((char *)(ts4_word)(a0) + 8) = t2;
    *(float *)((char *)(ts4_word)(a0) + 12) = t2;
    *(float *)((char *)(ts4_word)(a0) + 16) = t2;
    *(float *)((char *)(ts4_word)(a0) + 20) = t2;
    *(float *)((char *)(ts4_word)(a0) + 24) = t2;
    *(float *)((char *)(ts4_word)(a0) + 28) = t2;
    fn_831B0938((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6);
    return a0;
}

/* Loader_DLL.xex 0x8321C650: if_call_seq ts4l_msg_ctor_8321BA18, fn_830FFB68, fn_83109390 */
float fn_8321C650(ts4_word a0)
{
    float pf6;
    float pf7;
    ts4_word loc50[4];
    ts4_word loc60[6];
    float t1;
    ts4_word t3;
    int t4;

    t1 = (0.0f);
    pf7 = t1;
    if ((ts4_word)a0 != 0) {
        ts4l_msg_ctor_8321BA18((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0]);
        t3 = fn_830FFB68((ts4_word)a0);
        t4 = fn_83109390((ts4_word)t3, (ts4_word)(ts4_word)&loc60[0]);
        pf6 = t1;
        if ((int)t4 >= 0) {
            pf6 = (*(float *)((char *)loc50 + 0));
        }
        pf7 = pf6;
    }
    return pf7;
}

/* Loader_DLL.xex 0x8321EB08: call_seq ts4_set_u32_off30_83227258, u32@0x38, u32@0x3c, u32@0x40, u32@0x44, u32@0x48 */
ts4_word fn_8321EB08(ts4_word a0)
{
    float t2;
    float t3;
    float t4;
    ts4_word t5;

    ts4_set_u32_off30_83227258((ts4_word)a0);
    t2 = *(float *)lbl_8302A9FC;
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)0;
    t3 = *(float *)lbl_8302A9F8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)0;
    t4 = (1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 132) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 136) = t3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 72) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 140) = t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 76) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 124) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 128) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 264) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 268) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 272) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 276) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 280) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 284) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 92) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)0;
    t5 = fn_833E3A30((ts4_word)(a0 + 144), (ts4_word)0, (ts4_word)120);
    return t5;
}
