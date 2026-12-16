/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8353107C[];
extern char lbl_8353168C[];
ts4_word fn_830CCF68();
ts4_word fn_83120540();
ts4_word fn_83144868();
ts4_word ts4l_if_atomic_interlocked_dec_831413A0();
ts4_word ts4l_if_call_seq_u32_off0_83162F50();
void ts4l_if_call_seq_u32_off24_8315FC70();
ts4_word ts4l_import_RtlEnterCriticalSection_835173A8();
ts4_word ts4l_import_RtlLeaveCriticalSection_835173C8();
ts4_word ts4l_interlocked_831411B0();
ts4_word ts4l_release_83162DF0();

/* Loader_DLL.xex 0x830AE788: if_call_seq u32@0x2a9c, u32@0x2aa0, u32@0x0, u32@0x35ac, u32@0x35a8, u32@0x35ac */
void fn_830AE788(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word p9;
    ts4_word loc50[2];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t10;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 10908);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)t1;
        *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)t1;
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 10912);
        t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
        if ((int)(t2 & t3) != 0) {
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 13740);
            t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 13736);
            p9 = (ts4_word)t7;
            if ((ts4_word)t7 >= (ts4_word)t6) {
                t8 = fn_830CCF68((ts4_word)a0);
                p9 = (ts4_word)t8;
            }
            t10 = loc50[0];
            loc50[1] = (ts4_word)-1;
            loc50[0] = (ts4_word)(((((unsigned int)a1 >> 2) & 0x3fffffff) | (t10 & 0xc0000000)) | 1073741824);
            *(ts4_u64 *)((char *)(ts4_word)(p9) + 0) = (ts4_u64)*(ts4_u64 *)((char *)loc50 + 0);
            *(ts4_word *)((char *)(ts4_word)(a0) + 13736) = (ts4_word)(p9 + 8);
        }
    }
    return;
}

/* Loader_DLL.xex 0x8311B628: if_call_seq u32@0x3c, u32@0x40, ts4l_if_atomic_interlocked_dec_831413A0, u32@0x40, u32@0x34, u32@0x1c */
void fn_8311B628(ts4_word a0, ts4_word a1, int a2, int a3, ts4_word a4)
{
    int t1;
    ts4_word t4;
    ts4_word t5;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
    if ((int)t1 == 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        fn_83144868((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32)), (ts4_word)t5, (ts4_word)t4);
    } else {
        ts4l_if_atomic_interlocked_dec_831413A0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 64)));
        *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)a2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)a3;
    if ((int)a3 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)a4;
        if ((ts4_word)a4 != 0) {
            ts4l_interlocked_831411B0((ts4_word)a4);
        }
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
    if ((int)a2 > 0) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((((int)a2 * 28) + a1)) + -28));
    }
    return;
}

/* Loader_DLL.xex 0x8311E288: if_addr lbl_8353107C, ts4l_import_RtlEnterCriticalSection_835173A8, u32@0x0, u32@0x4, vcall, ts4l_import_RtlLeaveCriticalSection_835173C8 */
void fn_8311E288(ts4_word a0)
{

    if ((ts4_word)a0 != 0) {
        ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)(ts4_word)lbl_8353107C);
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 4))))((ts4_word)a0);
        ts4l_import_RtlLeaveCriticalSection_835173C8((ts4_word)(ts4_word)lbl_8353107C);
    }
    return;
}

/* Loader_DLL.xex 0x83160408: loop_call_seq u32@0x14, u32@0x4, ts4l_if_call_seq_u32_off0_83162F50, fn_83120540, u32@0x14, u32@0x18 */
void fn_83160408(ts4_word a0)
{
    ts4_word t1;
    ts4_word t6;
    ts4_word t13;
    ts4_word t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)t1 != 0) {
        ts4l_if_call_seq_u32_off0_83162F50((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 4)));
        fn_83120540((ts4_word)t1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    if ((ts4_word)t6 != 0) {
        ts4l_release_83162DF0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t6) + 4)));
        fn_83120540((ts4_word)t6);
        *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    while ((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28)) != 0) {
        t13 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        t14 = *(ts4_word *)((char *)(ts4_word)(t13) + 0);
        ts4l_if_call_seq_u32_off24_8315FC70((ts4_word)t13);
        fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28)));
        *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)t14;
    }
    return;
}

/* Loader_DLL.xex 0x83166680: loop_call_seq u32@lbl_8353168C, u32@lbl_8353168C, u32@0x18, u32@0x18, u32@0x8, u32@0x4 */
void fn_83166680(ts4_word a0)
{
    ts4_word lv5;
    ts4_word p10;
    ts4_word lv14;
    ts4_word p19;
    ts4_word lv23;
    ts4_word p28;
    ts4_word lv32;
    ts4_word p37;
    ts4_word t2;
    ts4_word t6;
    ts4_word t15;
    ts4_word t24;
    ts4_word t33;
    ts4_word t40;
    ts4_word t43;

    if ((ts4_word)a0 != 0) {
        t2 = *(ts4_word *)lbl_8353168C;
        if ((ts4_word)t2 == 0) {
            *(ts4_word *)lbl_8353168C = (ts4_word)a0;
        } else {
            lv5 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24));
            while ((ts4_word)lv5 != 0) {
                t6 = *(ts4_word *)((char *)(ts4_word)(lv5) + 8);
                fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv5) + 4)));
                fn_83120540((ts4_word)lv5);
                p10 = (ts4_word)t6;
                lv5 = p10;
            }
            lv14 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28));
            while ((ts4_word)lv14 != 0) {
                t15 = *(ts4_word *)((char *)(ts4_word)(lv14) + 8);
                fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv14) + 4)));
                fn_83120540((ts4_word)lv14);
                p19 = (ts4_word)t15;
                lv14 = p19;
            }
            lv23 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
            while ((ts4_word)lv23 != 0) {
                t24 = *(ts4_word *)((char *)(ts4_word)(lv23) + 8);
                fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv23) + 4)));
                fn_83120540((ts4_word)lv23);
                p28 = (ts4_word)t24;
                lv23 = p28;
            }
            lv32 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 184));
            while ((ts4_word)lv32 != 0) {
                t33 = *(ts4_word *)((char *)(ts4_word)(lv32) + 8);
                fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv32) + 4)));
                fn_83120540((ts4_word)lv32);
                p37 = (ts4_word)t33;
                lv32 = p37;
            }
            t40 = *(ts4_word *)((char *)(ts4_word)(a0) + 188);
            if ((ts4_word)t40 != 0) {
                fn_83120540((ts4_word)t40);
            }
            t43 = *(ts4_word *)((char *)(ts4_word)(a0) + 196);
            if ((ts4_word)t43 != 0) {
                fn_83120540((ts4_word)t43);
            }
            fn_83120540((ts4_word)a0);
        }
    }
    return;
}
