/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_881A8D88();
ts4_word fn_881A9968();
ts4_word ts4_call_seq_u32_off0_8815ED78();
ts4_word ts4_dc30_copy_88165FC8();
void ts4_destroy_owned_object();
ts4_word ts4_destroy_owned_range_881A8D28();
ts4_word ts4_if_call_seq_u32_lbl_88D45B38_881629B0();
ts4_word ts4_if_call_seq_u32_lbl_88D45B38_881884E0();
ts4_word ts4_loop_call_seq_u32_off18_88165F68();

/* Swing_DLL.xex 0x88162CC8: loop_call_seq u32@0x0, u32@0x0, u32@0x4, u32@0x8, u32@0x0, u32@0x0 */
ts4_word fn_88162CC8(ts4_word a0, ts4_word a1, int a2, int a3, ts4_word a4, ts4_word a5, ts4_word a6, int a7)
{
    unsigned int count;
    ts4_word t1346;
    ts4_word t1246;
    ts4_word t1046;
    ts4_word h1;
    ts4_word t446;
    ts4_word t246;
    ts4_word lv16;
    ts4_word lv17;
    ts4_word p20;
    ts4_word p21;
    ts4_word p33;
    ts4_word lv35;
    ts4_word p38;
    ts4_word t6;
    ts4_word t5;
    ts4_word t7;
    short t36;
    ts4_word t10;
    ts4_word t25;
    int t12;
    int t13;
    ts4_word t15;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)t36;
    h1 = (ts4_word)(0 + (char *)(ts4_word)(a0));
    if ((ts4_word)a1 != (ts4_word)a0) {
        t5 = *(volatile ts4_word *)(0 + (char *)(ts4_word)(a1));
        t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
        t6 = *(volatile ts4_word *)h1;
        count = ((int)(t7 - t5) / (int)48);
        if ((ts4_word)count > (ts4_word)((int)((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) - t6) / (int)48)) {
            if (count > 0u) {
                p33 = (ts4_word)(ts4_if_call_seq_u32_lbl_88D45B38_881884E0((ts4_word)(a0 + 8), (ts4_word)count));
            } else {
                p33 = (ts4_word)0;
            }
            lv35 = (ts4_word)t5;
            while ((ts4_word)lv35 != (ts4_word)t7) {
                if (0 != (int)((p33 - t5) + lv35)) {
                    t36 = ts4_call_seq_u32_off0_8815ED78((ts4_word)((p33 - t5) + lv35), (ts4_word)lv35);
                }
                p38 = (ts4_word)(48 + lv35);
                lv35 = p38;
            }
            t1346 = (*(ts4_word *)(4 + (char *)(ts4_word)(a0)));
            t1046 = (t1346);
            t446 = t1046;
            ts4_loop_call_seq_u32_off18_88165F68((ts4_word)(*(volatile ts4_word *)h1), (ts4_word)t446);
            ts4_destroy_owned_object((ts4_word)(((((*(ts4_word *)h1))))));
            *(ts4_word *)h1 = (ts4_word)p33;
            *(ts4_word *)(0 + (char *)(ts4_word)((8 + a0))) = (ts4_word)((((count << 1) + count) << 4) + p33);
        } else {
            t10 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
            if ((ts4_word)((int)(t10 - t6) / (int)48) >= (ts4_word)count) {
                t25 = ts4_dc30_copy_88165FC8((ts4_word)t5, (ts4_word)t7, (ts4_word)t6);
                t1246 = (*(ts4_word *)((char *)(ts4_word)(a0) + 4));
                ts4_loop_call_seq_u32_off18_88165F68((ts4_word)t25, (ts4_word)((t1246)));
            } else {
                ts4_dc30_copy_88165FC8((ts4_word)t5, (ts4_word)(t5 + ((((int)(t10 - t6) / (int)48) + (((int)(t10 - t6) / (int)48) << 1)) << 4)), (ts4_word)t6);
                t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
                t13 = *(ts4_word *)h1;
                t15 = *(ts4_word *)(4 + (char *)(ts4_word)(a1));
                lv16 = (ts4_word)t12;
                t246 = (((*(ts4_word *)((char *)(ts4_word)(a1) + 0))));
                lv17 = (ts4_word)(((((int)(t12 - t13) / (int)48) + (((int)(t12 - t13) / (int)48) << 1)) << 4) + t246);
                while ((ts4_word)lv17 != (ts4_word)t15) {
                    if (lv16) {
                        ts4_call_seq_u32_off0_8815ED78((ts4_word)lv16, (ts4_word)lv17);
                    }
                    p21 = (ts4_word)(lv17 + 48);
                    p20 = (ts4_word)(lv16 + 48);
                    lv16 = p20;
                    lv17 = p21;
                }
            }
        }
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)((((count << 1) + count) << 4) + ((((*(ts4_word *)h1)))));
    }
    return a0;
}

/* Swing_DLL.xex 0x881A84E8: loop_call_seq u32@0x0, u32@0x0, u32@0x4, u32@0x8, u32@0x0, u32@0x0 */
ts4_word fn_881A84E8(ts4_word a0, ts4_word a1, int a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, int a7)
{
    unsigned int count;
    ts4_word t1146;
    ts4_word h5;
    ts4_word t1046;
    ts4_word h4;
    ts4_word t946;
    ts4_word t846;
    ts4_word t546;
    ts4_word h3;
    ts4_word h2;
    ts4_word h1;
    ts4_word lv17;
    ts4_word lv16;
    ts4_word p21;
    ts4_word p20;
    ts4_word p33;
    ts4_word lv35;
    int t5;
    ts4_word p38;
    ts4_word t6;
    ts4_word t7;
    ts4_word t42;
    ts4_word t10;
    ts4_word t25;
    short t27;
    int t12;
    int t13;
    ts4_word t14;
    int t18;
    int t15;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)t27;
    (void)t18;
    h1 = (ts4_word)(0 + (char *)(ts4_word)(a0));
    h2 = (ts4_word)((char *)(ts4_word)(a1) + 0);
    h3 = (ts4_word)((char *)(ts4_word)(a1) + 4);
    h5 = (ts4_word)(4 + (char *)(ts4_word)(a0));
    h4 = (ts4_word)h5;
    if ((ts4_word)a1 != (ts4_word)a0) {
        t5 = *(ts4_word *)h2;
        t6 = *(ts4_word *)h1;
        t7 = *(volatile ts4_word *)h3;
        count = ((int)(t7 - t5) / (int)24);
        if ((ts4_word)count > (ts4_word)((int)((*(ts4_word *)(8 + (char *)(ts4_word)(a0))) - t6) / (int)24)) {
            if (count > 0u) {
                p33 = (ts4_word)(ts4_if_call_seq_u32_lbl_88D45B38_881629B0((ts4_word)(a0 + 8), (ts4_word)count));
            } else {
                p33 = (ts4_word)0;
            }
            lv35 = (ts4_word)t5;
            while ((ts4_word)lv35 != (ts4_word)t7) {
                if ((int)(lv35 + (p33 - t5)) != 0) {
                    fn_881A8D88((ts4_word)(lv35 + (p33 - t5)), (ts4_word)lv35);
                }
                p38 = (ts4_word)(24 + lv35);
                lv35 = p38;
            }
            t42 = *(volatile ts4_word *)h1;
            t546 = ((*(ts4_word *)h4));
            ts4_destroy_owned_range_881A8D28((ts4_word)t42, (ts4_word)(t546));
            t946 = (*(ts4_word *)h1);
            ts4_destroy_owned_object((ts4_word)((((t946)))));
            *(ts4_word *)((char *)(ts4_word)((a0 + 8)) + 0) = (ts4_word)(p33 + ((count + (count << 1)) << 3));
            *(ts4_word *)h1 = (ts4_word)p33;
        } else {
            t10 = *(ts4_word *)h5;
            if ((ts4_word)((int)(t10 - t6) / (int)24) >= (ts4_word)count) {
                t25 = fn_881A9968((ts4_word)t5, (ts4_word)t7, (ts4_word)t6);
                t1146 = (*(ts4_word *)h4);
                t846 = t1146;
                t27 = ts4_destroy_owned_range_881A8D28((ts4_word)t25, (ts4_word)((t846)));
            } else {
                fn_881A9968((ts4_word)t5, (ts4_word)(t5 + ((((int)(t10 - t6) / (int)24) + (((int)(t10 - t6) / (int)24) << 1)) << 3)), (ts4_word)t6);
                t13 = *(ts4_word *)h1;
                t12 = *(ts4_word *)h4;
                t14 = *(ts4_word *)h2;
                lv17 = (ts4_word)((((((int)(t12 - t13) / (int)24) << 1) + ((int)(t12 - t13) / (int)24)) << 3) + t14);
                t15 = *(ts4_word *)h3;
                lv16 = (ts4_word)t12;
                while ((ts4_word)lv17 != (ts4_word)t15) {
                    if (lv16) {
                        t18 = fn_881A8D88((ts4_word)lv16, (ts4_word)lv17);
                    }
                    p20 = (ts4_word)(24 + lv16);
                    p21 = (ts4_word)(lv17 + 24);
                    lv17 = p21;
                    lv16 = p20;
                }
            }
        }
        t1046 = (*(volatile ts4_word *)h1);
        *(ts4_word *)h4 = (ts4_word)(((count + (count << 1)) << 3) + (t1046));
    }
    return a0;
}
