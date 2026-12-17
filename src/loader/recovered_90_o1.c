/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_830ADF68();
ts4_word fn_833C2F50();
ts4_word fn_833C3578();
ts4_word fn_833C3A80();
ts4_word fn_833C3E68();
void ts4l_msg_write_831235E8();
void ts4l_set_buf_83123628();

/* Loader_DLL.xex 0x83123C68: call_seq ts4l_msg_write_831235E8, ts4l_set_buf_83123628, u32@0x10 */
void fn_83123C68(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, float f1, float f2, float f3, float f4, ts4_word a8)
{

    ts4l_msg_write_831235E8((ts4_word)a0, (ts4_word)a1, (ts4_word)17, (ts4_word)a3);
    ts4l_set_buf_83123628((ts4_word)a1, (ts4_word)a2, (ts4_word)20);
    *(float *)((char *)(ts4_word)(a2) + 0) = f1;
    *(float *)((char *)(ts4_word)(a2) + 4) = f2;
    *(float *)((char *)(ts4_word)(a2) + 8) = f3;
    *(float *)((char *)(ts4_word)(a2) + 12) = f4;
    *(ts4_word *)((char *)(ts4_word)(a2) + 16) = (ts4_word)a8;
}

/* Loader_DLL.xex 0x8315EB00: call_seq fn_830ADF68, u32@0x0 */
ts4_word fn_8315EB00(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7, ts4_word a8)
{
    ts4_word t1;

    (void)a0;
    (void)a5;
    (void)a6;
    t1 = fn_830ADF68((ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a8);
    *(ts4_word *)((char *)(ts4_word)(a7) + 0) = (ts4_word)t1;
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x831E1140: set u32@0x0 */
ts4_word fn_831E1140(int a0, int a1, ts4_word a2, ts4_word a3, int a4, ts4_word a5, int a6, ts4_word a7, ts4_word a8)
{

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a7;
    *(volatile ts4_word *)(0 + (char *)(ts4_word)(a6)) = (ts4_word)(a8);
    return 0;
}

/* Loader_DLL.xex 0x833C4650: if_call_seq fn_833C2F50, fn_833C2F50, fn_833C2F50, fn_833C3578, fn_833C3578, fn_833C3578 */
void fn_833C4650(ts4_word a0, ts4_word a1, ts4_word a2, int a3, int a4, int a5, int a6, int a7, ts4_word a8, ts4_word a9, ts4_word a10)
{

    if ((int)a5 != 0) {
        fn_833C2F50((ts4_word)a0, (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C2F50((ts4_word)a1, (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
        fn_833C2F50((ts4_word)a2, (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a6 != 0) {
        fn_833C3578((ts4_word)((a9 << 4) + a0), (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C3578((ts4_word)((a10 << 3) + a1), (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
        fn_833C3578((ts4_word)((a10 << 3) + a2), (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a7 != 0) {
        fn_833C2F50((ts4_word)((a9 << 3) + a0), (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C2F50((ts4_word)(a0 + 8), (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
    }
    if ((int)a3 != 0) {
        fn_833C2F50((ts4_word)a0, (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
        fn_833C2F50((ts4_word)a1, (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
        fn_833C2F50((ts4_word)a2, (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a4 != 0) {
        fn_833C3578((ts4_word)(a0 + 16), (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
        fn_833C3578((ts4_word)(a1 + 8), (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
        fn_833C3578((ts4_word)(a2 + 8), (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
    }
    return;
}

/* Loader_DLL.xex 0x833C4810: if_call_seq fn_833C3A80, fn_833C3A80, fn_833C3A80, fn_833C3E68, fn_833C3E68, fn_833C3E68 */
void fn_833C4810(ts4_word a0, ts4_word a1, ts4_word a2, int a3, int a4, int a5, int a6, int a7, ts4_word a8, ts4_word a9, ts4_word a10)
{

    if ((int)a5 != 0) {
        fn_833C3A80((ts4_word)a0, (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C3A80((ts4_word)a1, (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
        fn_833C3A80((ts4_word)a2, (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a6 != 0) {
        fn_833C3E68((ts4_word)((a9 << 4) + a0), (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C3E68((ts4_word)((a10 << 3) + a1), (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
        fn_833C3E68((ts4_word)((a10 << 3) + a2), (ts4_word)a10, (ts4_word)1, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a7 != 0) {
        fn_833C3A80((ts4_word)((a9 << 3) + a0), (ts4_word)a9, (ts4_word)1, (ts4_word)16, (ts4_word)a8);
        fn_833C3A80((ts4_word)(a0 + 8), (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
    }
    if ((int)a3 != 0) {
        fn_833C3A80((ts4_word)a0, (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
        fn_833C3A80((ts4_word)a1, (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
        fn_833C3A80((ts4_word)a2, (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
    }
    if ((int)a4 != 0) {
        fn_833C3E68((ts4_word)(a0 + 16), (ts4_word)1, (ts4_word)a9, (ts4_word)16, (ts4_word)a8);
        fn_833C3E68((ts4_word)(a1 + 8), (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
        fn_833C3E68((ts4_word)(a2 + 8), (ts4_word)1, (ts4_word)a10, (ts4_word)8, (ts4_word)a8);
    }
    return;
}
