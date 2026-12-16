/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_880B4540[];
extern char lbl_880B4598[];
extern char lbl_880B6854[];
extern char lbl_880B6958[];
extern char lbl_880B69C0[];
extern char lbl_880B9778[];
extern char lbl_880B9788[];
extern char lbl_880B97F0[];
extern char lbl_88C42CC8[];
ts4_word NtAllocateVirtualMemory();
ts4_word NtProtectVirtualMemory();
ts4_word fn_885DC838(ts4_word, ts4_word, ...);
ts4_word fn_885DCE58();
void ts4_forward_record_status();
ts4_word ts4_if_call_seq_lbl_880B4540_885DCCA8();
ts4_word ts4_if_call_seq_u32_off44_885DCD38();
void ts4_if_call_seq_u32_off4_887E1B80();
ts4_word ts4_record_status();
void ts4_tsu_cleanup_end();
ts4_word ts4_vec_erase_one_881AAE10();

/* Swing_DLL.xex 0x8857C7D0: if_call_seq NtAllocateVirtualMemory, ts4_record_status */
ts4_word fn_8857C7D0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p4;
    int t1;
    ts4_word t3;

    t1 = NtAllocateVirtualMemory((ts4_word)(ts4_word)&a0, (ts4_word)(ts4_word)&a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)0);
    if ((int)t1 >= 0) {
        t3 = a0;
        p4 = (ts4_word)t3;
    } else {
        ts4_record_status((ts4_word)t1);
        p4 = (ts4_word)0;
    }
    return p4;
}

/* Swing_DLL.xex 0x88581AA0: if_call_seq NtProtectVirtualMemory, ts4_forward_record_status */
ts4_word fn_88581AA0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p3;
    int t1;

    t1 = NtProtectVirtualMemory((ts4_word)(ts4_word)&a0, (ts4_word)(ts4_word)&a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)0);
    if ((int)t1 >= 0) {
        p3 = (ts4_word)1;
    } else {
        ts4_forward_record_status((ts4_word)t1);
        p3 = (ts4_word)0;
    }
    return p3;
}

/* Swing_DLL.xex 0x885DCE58: if_addr lbl_880B4540, lbl_880B6958, lbl_880B6854, fn_885DC838, u32@0x4, u32@0x0 */
ts4_word fn_885DCE58(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word p9;
    ts4_word t3;
    ts4_word t5;

    (void)a4;
    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B6854, (ts4_word)(ts4_word)lbl_880B6958, (ts4_word)1177, (ts4_word)a5, (ts4_word)a6);
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    t5 = ((ts4_word (*)(ts4_word, ts4_word))(t3))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)16);
    if ((int)t5 == 0) {
        fn_885DC838((ts4_word)0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B69C0, (ts4_word)(ts4_word)lbl_880B6958, (ts4_word)1186);
        p9 = (ts4_word)16;
    } else {
        *(ts4_word *)((char *)(ts4_word)(t5) + 4) = (ts4_word)a1;
        *(ts4_word *)((char *)(ts4_word)(t5) + 8) = (ts4_word)a2;
        *(ts4_word *)((char *)(ts4_word)(t5) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t5) + 12) = (ts4_word)a3;
        ts4_if_call_seq_lbl_880B4540_885DCCA8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 2436)), (ts4_word)t5);
        p9 = (ts4_word)0;
    }
    return p9;
}

/* Swing_DLL.xex 0x885DD6D8: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_if_call_seq_u32_off44_885DCD38, ts4_if_call_seq_u32_off44_885DCD38 */
ts4_word fn_885DD6D8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word p15;
    ts4_word t3;
    ts4_word t4;

    (void)a1;
    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)817, (ts4_word)a5);
    }
    t3 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)163);
    t4 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)165);
    if ((ts4_word)t3 != 0 && (ts4_word)t4 == 0) {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)5, (ts4_word)0, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 28)), (ts4_word)7, (ts4_word)1);
        }
        p15 = (ts4_word)1;
    } else {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)5, (ts4_word)0, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 28)), (ts4_word)7, (ts4_word)0);
        }
        p15 = (ts4_word)0;
    }
    return p15;
}

/* Swing_DLL.xex 0x885DDAB8: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_if_call_seq_u32_off44_885DCD38, ts4_if_call_seq_u32_off44_885DCD38 */
ts4_word fn_885DDAB8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word p15;
    ts4_word t3;
    ts4_word t4;

    (void)a1;
    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)1097, (ts4_word)a5);
    }
    t3 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)163);
    t4 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)165);
    if ((ts4_word)t3 != 0 && (ts4_word)t4 != 0) {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)9, (ts4_word)0, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 60)), (ts4_word)15, (ts4_word)1);
        }
        p15 = (ts4_word)1;
    } else {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)9, (ts4_word)0, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 60)), (ts4_word)15, (ts4_word)0);
        }
        p15 = (ts4_word)0;
    }
    return p15;
}

/* Swing_DLL.xex 0x885DDF20: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_if_call_seq_u32_off44_885DCD38, fn_885DCE58 */
ts4_word fn_885DDF20(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word p14;
    ts4_word t3;

    (void)a1;
    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)1316, (ts4_word)a5);
    }
    t3 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)170);
    if ((ts4_word)t3 == 0) {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)13, (ts4_word)0, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 76)), (ts4_word)19, (ts4_word)1);
        }
        p14 = (ts4_word)1;
    } else {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)13, (ts4_word)0, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B9778, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 76)), (ts4_word)19, (ts4_word)0);
        }
        p14 = (ts4_word)0;
    }
    return p14;
}

/* Swing_DLL.xex 0x885DFB70: if_addr lbl_880B9788, lbl_880B4598, lbl_880B4540, fn_885DC838, ts4_if_call_seq_u32_off44_885DCD38, fn_885DCE58 */
ts4_word fn_885DFB70(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word p14;
    ts4_word t3;

    if ((ts4_word)a0 == 0) {
        fn_885DC838((ts4_word)a0, (ts4_word)(ts4_word)lbl_880B4540, (ts4_word)(ts4_word)lbl_880B4598, (ts4_word)(ts4_word)lbl_880B9788, (ts4_word)2690, (ts4_word)a5);
    }
    t3 = ts4_if_call_seq_u32_off44_885DCD38((ts4_word)a0, (ts4_word)157);
    if ((ts4_word)t3 == 1) {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)39, (ts4_word)0, (ts4_word)0);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 364)), (ts4_word)91, (ts4_word)a1, (ts4_word)0);
        }
        p14 = (ts4_word)0;
    } else {
        if ((ts4_word)a2 != 0) {
            ((ts4_word (*)())fn_885DCE58)((ts4_word)a2, (ts4_word)39, (ts4_word)0, (ts4_word)1);
        }
        if ((ts4_word)a3 != 0 && (ts4_word)a4 != 0) {
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(a3))((ts4_word)a4, (ts4_word)(ts4_word)lbl_880B97F0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88C42CC8) + 364)), (ts4_word)91, (ts4_word)a1, (ts4_word)1);
        }
        p14 = (ts4_word)1;
    }
    return p14;
}

/* Swing_DLL.xex 0x887E2A70: loop_call_seq u32@0xc, u32@0x8, u32@0x8, u32@0x0, u32@0x10, u32@0x8 */
ts4_word fn_887E2A70(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word lv4;
    ts4_word p22;
    ts4_word p23;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t11;
    ts4_word t12;
    ts4_word t15;
    ts4_word t16;
    ts4_word t18;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((ts4_word)t2 != (ts4_word)t1) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
        lv4 = (ts4_word)t2;
        do {
            t11 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(lv4) + 0))) + 16);
            t12 = *(ts4_word *)((char *)(ts4_word)(t11) + 8);
            if ((ts4_word)t12 == (ts4_word)t3) {
                t15 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
                t16 = *(ts4_word *)((char *)(ts4_word)(t11) + 4);
                if ((ts4_word)t16 != (ts4_word)t15) {
                    ts4_if_call_seq_u32_off4_887E1B80((ts4_word)a0, (ts4_word)t11, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)t12, (ts4_word)t16, (ts4_word)t15);
                    t18 = *(ts4_word *)((char *)(ts4_word)(lv4) + 0);
                    if ((ts4_word)t18 != 0) {
                        ts4_tsu_cleanup_end((ts4_word)t18);
                    }
                    ts4_vec_erase_one_881AAE10((ts4_word)(a0 + 8), (ts4_word)lv4);
                    break;
                }
                return 0;
            }
            p22 = (ts4_word)(lv4 + 4);
            lv4 = p22;
        } while ((ts4_word)p22 != (ts4_word)t1);
        p23 = (ts4_word)1;
    } else {
        p23 = (ts4_word)1;
    }
    return p23;
}
