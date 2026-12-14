/* Shared instruction families, checked with Xbox MSVC 16.00.10224.00.
   Function suffixes identify the target module's original addresses. */
typedef unsigned long ts4_word;
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedExchange)
#endif

extern char lbl_880AEBBC[];
extern char lbl_88C32048[];
extern long _InterlockedExchange(volatile long *value, long v);
ts4_word RtlInitAnsiString();
ts4_word XMsgStartIORequest();
ts4_word XexCheckExecutablePrivilege();
ts4_word fn_88582660();
ts4_word fn_88584360();
ts4_word fn_88599D88();
ts4_word fn_885CF628();
ts4_word fn_885D0000();
ts4_word ts4_call_seq_u32_off38_88584728();
ts4_word ts4_if_get_u32_off0_885CF1F0();
ts4_word ts4_loop_get_u32_off8_885D9D10();
ts4_word ts4_record_status();
void __emit(unsigned int opcode);
void ts4_pool_free_885B72F0();

ts4_word fn_8859AA28(ts4_word a0, ts4_word a1)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word loc50[6];
    ts4_word t1;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    unsigned short t17;
    ts4_word t18;
    ts4_word t19;
    ts4_word t22;
    ts4_word t25;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 44))) + 8))))((ts4_word)(t1 + 44));
    fn_88599D88((ts4_word)a0);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 180);
    if ((ts4_word)t6 != 0) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t7 != 0) {
            p9 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
        } else {
            p9 = (ts4_word)0;
        }
        p10 = (ts4_word)p9;
    } else {
        p10 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p10;
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
    t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 144);
    ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t12) + 0))) + 56))))((ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 8)) / (ts4_u64)(*(ts4_word *)((char *)(ts4_word)(a0) + 204)));
    t17 = *(unsigned short *)((char *)(ts4_word)(a0) + 216);
    if ((ts4_word)t17 == 2) {
        t18 = *(ts4_word *)((char *)(ts4_word)(a0) + 204);
        t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_s64)((ts4_s64)(ts4_word)(((t18 << 1) / t19) + -12)) * (ts4_s64)(*(ts4_u64 *)((char *)(ts4_word)(a1) + 8)));
    }
    t22 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    t25 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t22) + 44))) + 20))))((ts4_word)(t22 + 44));
    return t25;
}

ts4_word fn_885D01A0(ts4_word a0)
{
    ts4_word t1;
    int t3;
    ts4_word t7;
    ts4_word t13;
    ts4_word t20;
    ts4_word t24;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880AEBBC;
    if ((ts4_word)t1 != 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 36);
        if ((int)t3 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)0;
        } else {
            ts4_pool_free_885B72F0((ts4_word)t1);
        }
    }
    do {
        t7 = fn_885CF628((ts4_word)(a0 + 132));
        if ((ts4_word)t7 == 0) {
            t13 = *(ts4_word *)((char *)(ts4_word)(a0) + 252);
            if ((ts4_word)t13 != 0) {
                ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t13) + 0))) + 36))))((ts4_word)t13);
            }
            ts4_if_get_u32_off0_885CF1F0((ts4_word)(a0 + 252));
            ts4_if_get_u32_off0_885CF1F0((ts4_word)(a0 + 256));
            t20 = *(ts4_word *)((char *)(ts4_word)(a0) + 120);
            if ((ts4_word)t20 != 0) {
                ts4_pool_free_885B72F0((ts4_word)t20);
                *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
            }
            *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
            fn_885D0000((ts4_word)(a0 + 132));
            t24 = ts4_loop_get_u32_off8_885D9D10((ts4_word)a0);
            return t24;
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(t7) + 36);
        if ((int)t10 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t7) + 36) = (ts4_word)0;
        } else {
            ts4_pool_free_885B72F0((ts4_word)t7);
        }
    } while (1);
}

ts4_word fn_8857A338(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p3;
    ts4_word p4;
    ts4_word p8;
    ts4_word p9;
    ts4_word p10;
    ts4_word p11;
    ts4_word loc50[8];
    ts4_word t5;
    int t6;
    ts4_word t7;
    int t1;
    ts4_word t2;

    loc50[0] = (ts4_word)a0;
    loc50[4] = (ts4_word)a1;
    loc50[5] = (ts4_word)a2;
    loc50[6] = (ts4_word)a3;
    *(ts4_u64 *)((char *)loc50 + 8) = (ts4_u64)0;
    if ((ts4_word)(a1 & 0xf0000000) == (ts4_word)(1073741824)) {
        t5 = XexCheckExecutablePrivilege((ts4_word)36);
        if ((ts4_word)t5 == 0) {
            p10 = (ts4_word)5;
        } else {
            t6 = XMsgStartIORequest((ts4_word)251, (ts4_word)((720896) | 7), (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)32);
            if ((int)t6 < 0) {
                p9 = (ts4_word)1627;
            } else {
                if ((ts4_word)a4 == 0) {
                    t7 = fn_88582660((ts4_word)t6);
                    p8 = (ts4_word)((t7 != 0) ? 1627 : 0);
                } else {
                    p8 = (ts4_word)997;
                }
                p9 = (ts4_word)p8;
            }
            p10 = (ts4_word)p9;
        }
        p11 = (ts4_word)p10;
    } else {
        t1 = XMsgStartIORequest((ts4_word)251, (ts4_word)((720896) | 7), (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)32);
        if ((int)t1 < 0) {
            p4 = (ts4_word)1627;
        } else {
            if ((ts4_word)a4 == 0) {
                t2 = fn_88582660((ts4_word)t1);
                p3 = (ts4_word)((t2 != 0) ? 1627 : 0);
            } else {
                p3 = (ts4_word)997;
            }
            p4 = (ts4_word)p3;
        }
        p11 = (ts4_word)p4;
    }
    return p11;
}

ts4_word fn_8859BC18(ts4_word a0, ts4_word a1)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word t1;
    ts4_word t6;
    ts4_word t7;
    ts4_u64 t12;
    ts4_word t14;
    ts4_word t17;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 44))) + 8))))((ts4_word)(t1 + 44));
    fn_88599D88((ts4_word)a0);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 180);
    if ((ts4_word)t6 != 0) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t7 != 0) {
            p9 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
        } else {
            p9 = (ts4_word)0;
        }
        p10 = (ts4_word)p9;
    } else {
        p10 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p10;
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
    t12 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 496);
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_u64)t12 / (ts4_u64)((*(ts4_word *)((char *)(ts4_word)(a0) + 64)) << 1));
    t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    t17 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t14) + 44))) + 20))))((ts4_word)(t14 + 44));
    return t17;
}

void fn_885CFC90(ts4_word a0)
{
    ts4_word p18;
    ts4_word t1;
    ts4_word t3;
    ts4_word t4;
    int t5;
    ts4_word t6;
    ts4_word t10;
    ts4_word t11;
    ts4_word t13;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;

    t1 = fn_885CF628((ts4_word)(a0 + 132));
    *(ts4_word *)((char *)(ts4_word)(a0) + 184) = (ts4_word)t1;
    if ((int)t1 != 0) {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 264);
        if ((ts4_word)t3 != 0) {
            t5 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
            t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 0);
            t6 = *(ts4_word *)((char *)(ts4_word)(t1) + 4);
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t4) + 32))))((ts4_word)t3, (ts4_word)t6, (ts4_word)t5);
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
        t11 = *(ts4_word *)((char *)(ts4_word)(t10) + 16);
        *(ts4_word *)((char *)(ts4_word)(a0) + 188) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t10) + 0)) + t11);
        t15 = *(ts4_word *)((char *)(ts4_word)(t10) + 28);
        t13 = *(ts4_word *)((char *)(ts4_word)(t10) + 0);
        t14 = *(ts4_word *)((char *)(ts4_word)(t10) + 16);
        t16 = *(ts4_word *)((char *)(ts4_word)(t10) + 24);
        if ((ts4_word)(t14 + t13) < (ts4_word)((t15 + t16) + t13)) {
            p18 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t10) + 32));
        } else {
            p18 = (ts4_word)0;
        }
        *(ts4_word *)(192 + (char *)(ts4_word)(a0)) = (ts4_word)p18;
    }
    return;
}

ts4_word fn_8857C3D8(ts4_word a0, ts4_word a1)
{
    ts4_word p6;
    ts4_word loc50[2];
    ts4_word loc68[2];
    ts4_word loc58[3];
    ts4_word loc70[84];
    ts4_word t2;
    ts4_word t4;

    loc50[0] = (ts4_word)0;
    RtlInitAnsiString((ts4_word)(ts4_word)&loc68[0], (ts4_word)a0);
    loc58[0] = (ts4_word)-3;
    loc58[2] = (ts4_word)64;
    loc58[1] = (ts4_word)(ts4_word)&loc68[0];
    t2 = fn_88584360((ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&loc70[0], (ts4_word)328, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t2 < 0) {
        ts4_record_status((ts4_word)t2);
        p6 = (ts4_word)-1;
    } else {
        ts4_call_seq_u32_off38_88584728((ts4_word)(ts4_word)&loc70[0], (ts4_word)a1);
        t4 = loc50[0];
        p6 = (ts4_word)t4;
    }
    return p6;
}

ts4_word fn_885AA098(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word c4;
    ts4_word lv5;
    ts4_word p7;
    ts4_word p8;
    ts4_word p10;
    ts4_word t1;
    ts4_word t3;
    ts4_word t11;
    ts4_word t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    if ((ts4_word)a1 < (ts4_word)t1) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        p8 = (ts4_word)t3;
        if ((ts4_word)a1 != 0) {
            c4 = (ts4_word)a1;
            lv5 = (ts4_word)t3;
            do {
                p7 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv5) + 4));
                lv5 = p7;
            } while (--c4 != 0);
            p8 = (ts4_word)lv5;
        }
        p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(p8) + 0));
    } else {
        p10 = (ts4_word)0;
    }
    t11 = *(ts4_word *)((char *)(ts4_word)(p10) + 0);
    t14 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t11) + 0))) + 24))))((ts4_word)t11, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t14;
    return t14;
}

void fn_885CF480(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;

    t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 240)), (long)0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
    if ((ts4_word)t2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 4));
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 188);
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)(t5 - (*(ts4_word *)((char *)(ts4_word)(t4) + 0)));
    } else {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)0;
    }
    *(ts4_u64 *)((char *)(ts4_word)(t1) + 8) = (ts4_u64)(*(ts4_u64 *)((char *)(ts4_word)(a0) + 200));
    __emit(0x7C2004AC); /* lwsync before publishing the updated buffer */
    *(ts4_word *)((char *)(ts4_word)((a0 + 240)) + 0) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 248) = (ts4_word)1;
    return;
}

ts4_word fn_88584630(ts4_word a0, ts4_word a1)
{
    ts4_word p5;
    ts4_word loc60[16];
    ts4_word loc50[4];
    int t3;

    t3 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_88C32048)) + 32))))((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc60[0], (ts4_word)56, (ts4_word)34);
    if ((int)t3 < 0) {
        ts4_record_status((ts4_word)t3);
        p5 = (ts4_word)0;
    } else {
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)*(ts4_u64 *)((char *)loc60 + 40);
        p5 = (ts4_word)1;
    }
    return p5;
}

void fn_88291248(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;
    ts4_word t2;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)((((((t2) >> 20) + 512) & 0x1000) + (t2 & 0x1fffffff)) - 1073741824);
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 12))) + 0) = (ts4_word)(3221225472);
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    return;
}
