/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char g_ts4_default_script_value[];
extern char g_ts4_script_constants[];
extern char lbl_8802952C[];
extern char lbl_88B3302C[];
extern char lbl_88CACF08[];
extern char lbl_88D45954[];
ts4_word KeTlsGetValue();
ts4_word fn_8818EB10();
ts4_word fn_881F0388();
ts4_word fn_88315F10();
ts4_word ts4_clear_script_prop_B1CA7E98_888C8190();
ts4_word ts4_find_record_by_key_881877A8();
ts4_word ts4_hash_find_null_888E1D40();
void ts4_hashtable_rehash_881EFC90();
ts4_word ts4_loop_get_u32_off0_88335CA0();
ts4_word ts4_node_pool_alloc_8818F1D8();
ts4_word ts4_ratio_counts_reset_881C5AA8();
ts4_word ts4_string_table_find_881EED78();

/* Swing_DLL.xex 0x881EDE90: if_call_seq ts4_string_table_find_881EED78, u32@0x14, u32@0x14, u32@0x1c, ts4_ratio_counts_reset_881C5AA8, ts4_node_pool_alloc_8818F1D8 */
ts4_word fn_881EDE90(ts4_word a0, ts4_word a1)
{
    ts4_word h2;
    ts4_word t121;
    ts4_word h1;
    ts4_word loc50[1];
    ts4_word loc54[1];
    ts4_word loc58[2];
    ts4_word t1;
    ts4_word t3;
    ts4_word t7;
    int t9;
    float t10;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;
    ts4_word t17;
    ts4_word t18;

    t1 = ts4_string_table_find_881EED78((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc58[0]);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 24);
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)t1 == 0) {
        t3 = *(volatile ts4_word *)h2;
        if (0 == (ts4_word)t3) {
            t121 = (*(volatile ts4_word *)((char *)(ts4_word)(a0) + 28));
            ts4_ratio_counts_reset_881C5AA8((ts4_word)a0, (ts4_word)t121, (ts4_word)1);
        }
        t7 = ts4_node_pool_alloc_8818F1D8((ts4_word)a0);
        if (t7) {
            fn_8818EB10((ts4_word)t7, (ts4_word)a1);
            t9 = loc50[0];
            t10 = *(float *)g_ts4_script_constants;
            *(volatile float *)(36 + (char *)(ts4_word)(t7)) = t10;
            *(volatile float *)((char *)(ts4_word)(t7) + 40) = t10;
            *(volatile ts4_word *)(48 + (char *)(ts4_word)(t7)) = (ts4_word)t9;
        }
        t12 = loc54[0];
        t13 = *(volatile ts4_word *)h1;
        t14 = *(volatile ts4_word *)h2;
        *(volatile ts4_word *)h1 = (ts4_word)(t13 + 1);
        *(volatile ts4_word *)((char *)(ts4_word)(t7) + 44) = (ts4_word)(*(volatile ts4_word *)(t14 + (char *)(ts4_word)((t12 << 2))));
        *(volatile ts4_word *)((char *)(ts4_word)((*(ts4_word *)h2)) + (t12 << 2)) = (ts4_word)t7;
        t17 = *(volatile ts4_word *)h1;
        t18 = *(volatile ts4_word *)(44 + (char *)(ts4_word)(a0));
        if ((ts4_word)t17 > (ts4_word)t18 && (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 52)) == 0) {
            ts4_hashtable_rehash_881EFC90((ts4_word)a0, (ts4_word)(fn_881F0388((ts4_word)a0, (ts4_word)t17)));
        }
        return (t7 + 4);
    }
    return (t1 + 4);
}

/* Swing_DLL.xex 0x88336AD8: if_call_seq u32@0x14, u32@0x14, u32@0x4, u32@0x0, u32@0x0, u32@0x0 */
ts4_word fn_88336AD8(int a0, int a1, ts4_word a2)
{
    ts4_word p15;
    int p16;
    int t4;
    ts4_word t3;
    int t5;
    ts4_word t7;
    short t13;

    (void)t13;
    if ((ts4_word)a1 == 0) {
        p16 = (ts4_word)37;
    } else {
        if ((ts4_word)a0 != (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 20))) {
            p15 = (ts4_word)40;
        } else {
            t3 = *(volatile ts4_word *)(4 + (char *)(ts4_word)(a1));
            t4 = *(volatile ts4_word *)(0 + (char *)(ts4_word)(a1));
            *(volatile ts4_word *)((char *)(ts4_word)(t3) + 0) = (ts4_word)t4;
            t5 = *(volatile ts4_word *)(0 + (char *)(ts4_word)(a1));
            *(volatile ts4_word *)(4 + (char *)(ts4_word)(t5)) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 4));
            t7 = *(volatile ts4_word *)(32 + (char *)(ts4_word)(a1));
            *(volatile ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)a1;
            *(volatile ts4_word *)(0 + (char *)(ts4_word)(a1)) = (ts4_word)a1;
            *(volatile ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)-1;
            *(volatile ts4_word *)(8 + (char *)(ts4_word)(a1)) = (ts4_word)0;
            if ((int)t7 == 0) {
                fn_88315F10((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_88B3302C)) + 4)), (ts4_word)a1, (ts4_word)(ts4_word)lbl_8802952C, (ts4_word)3096, (ts4_word)t5, (ts4_word)0, (ts4_word)t4);
            }
            *(volatile ts4_word *)((char *)(ts4_word)(a0) + 200) += -1;
            if ((ts4_word)(a2 & 0xff) == 0) {
                t13 = ts4_loop_get_u32_off0_88335CA0((ts4_word)a0);
            }
            p15 = (ts4_word)0;
        }
        p16 = (ts4_word)p15;
    }
    return p16;
}

/* Swing_DLL.xex 0x88558D60: if_get u32@0x8, u32@0x1c, u32@lbl_88CACF08, KeTlsGetValue, u32@0x20, u32@0x2c */
ts4_word fn_88558D60(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h2;
    ts4_word t208;
    ts4_word h1;
    ts4_word p9;
    int t1;
    ts4_word t3;
    ts4_word t4;
    ts4_word t8;

    (void)a1;
    (void)a2;
    t1 = *(ts4_word *)(8 + (char *)(ts4_word)(a0));
    *(ts4_word *)(28 + (char *)(ts4_word)(a3)) = (ts4_word)t1;
    t3 = KeTlsGetValue((ts4_word)(*(ts4_word *)lbl_88CACF08));
    h2 = (ts4_word)((16 + t1) & 0xfffffff0);
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 32);
    h1 = (ts4_word)(t4 + h2);
    if ((ts4_word)h1 <= (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 44))) {
        p9 = (ts4_word)t4;
        *(ts4_word *)((char *)(ts4_word)(t3) + 32) = (ts4_word)h1;
    } else {
        t208 = (*(ts4_word *)(0 + (char *)(ts4_word)(t3)));
        t8 = ((ts4_word (*)(ts4_word, ts4_word))(((*(ts4_word *)((char *)(ts4_word)(t208) + 20)))))((ts4_word)t3, (ts4_word)h2);
        p9 = (ts4_word)t8;
    }
    *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)1000;
    *(ts4_word *)(24 + (char *)(ts4_word)(a3)) = (ts4_word)p9;
    *(ts4_word *)((char *)(ts4_word)(a3) + 16) = (ts4_word)3;
    *(ts4_word *)((char *)(ts4_word)(a3) + 20) = (ts4_word)4;
    *(ts4_word *)(12 + (char *)(ts4_word)(a3)) = (ts4_word)1000;
    *(ts4_word *)(4 + (char *)(ts4_word)(a3)) = (ts4_word)1000;
    *(ts4_word *)(0 + (char *)(ts4_word)(a3)) = (ts4_word)2;
    return 0;
}

/* Swing_DLL.xex 0x887969E8: if_call_seq u32@0x10, u32@0x384, u32@g_ts4_default_script_value, u32@0x380, u32@0x0, g_ts4_script_constants */
ts4_word fn_887969E8(ts4_word a0)
{
    ts4_word t218;
    ts4_word t118;
    double pf9;
    double pf12;
    ts4_word t1;
    int p5;
    ts4_word t6;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;

    {
        ts4_word loc50[4];
        t1 = *(volatile ts4_word *)(16 + (char *)(ts4_word)(a0));
        if ((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 900)) > 0) {
            p5 = (ts4_word)(*(volatile ts4_word *)(896 + (char *)(ts4_word)(t1)));
        } else {
            p5 = (ts4_word)((*(ts4_word *)g_ts4_default_script_value));
        }
        t6 = *(volatile ts4_word *)(0 + (char *)(ts4_word)(p5));
        if (4 == (int)t6) {
            pf12 = (*(double *)(8 + (char *)(ts4_word)(p5)));
        } else {
            if ((int)t6 == 1) {
                pf9 = ((double)((ts4_s64)(int)(*(volatile ts4_word *)(8 + (char *)(ts4_word)(p5)))));
            } else {
                pf9 = (*(double *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 88));
            }
            pf12 = pf9;
        }
        t14 = *(volatile ts4_word *)lbl_88D45954;
        loc50[0] = (ts4_word)(ts4_word)(pf12);
        t15 = ts4_hash_find_null_888E1D40();
        t16 = ts4_find_record_by_key_881877A8((ts4_word)t15, (ts4_word)(ts4_word)&loc50[0]);
    }
    if (t16) {
        t218 = (*(volatile ts4_word *)((char *)(ts4_word)(t16) + 40));
        t118 = t218;
        *(volatile ts4_word *)((char *)(ts4_word)(t16) + 36) = (ts4_word)t118;
        ts4_clear_script_prop_B1CA7E98_888C8190((ts4_word)t14);
    }
    return 0;
}
