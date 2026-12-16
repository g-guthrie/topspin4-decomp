/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88040140[];
extern char lbl_88040148[];
extern char lbl_88041928[];
extern char lbl_88042C70[];
ts4_word fn_8818EB10();
ts4_word fn_881F0388();
ts4_word fn_88282218();
void fn_8841C428();
ts4_word fn_88423730();
ts4_word fn_884284A8();
ts4_word fn_88540548(ts4_word, ts4_word, float, ts4_word);
ts4_word ts4_call_seq_fn_88428B48_88433568();
ts4_word ts4_call_seq_u32_off18c_883189A8();
ts4_word ts4_call_seq_u32_off4_88428B48();
void ts4_destroy_owned_object();
ts4_word ts4_get_u32_off0_8841EAC8();
ts4_word ts4_get_u32_off0_88428960();
ts4_word ts4_get_u32_off0_88428998();
ts4_word ts4_get_u32_off4_8841EAD0();
void ts4_hashtable_rehash_881EF828();
ts4_word ts4_if_call_seq_u32_off4_88428890();
ts4_word ts4_index_u64_array_at_field0_88428AB0();
ts4_word ts4_node_pool_alloc_8818F1D8();
ts4_word ts4_ratio_counts_reset_881C5AA8();
ts4_word ts4_strdup_tls_884214A8();
ts4_word ts4_string_table_find_881EEC90();
ts4_word ts4_traced_t2_8848C888();
ts4_word ts4_traced_t3_8848D568();
ts4_word ts4_vector_erase_range_88280BA0();

/* Swing_DLL.xex 0x881EDBF0: if_call_seq ts4_string_table_find_881EEC90, u32@0x14, u32@0x14, u32@0x1c, ts4_ratio_counts_reset_881C5AA8, ts4_node_pool_alloc_8818F1D8 */
ts4_word fn_881EDBF0(ts4_word a0, ts4_word a1)
{
    ts4_word h2;
    ts4_word h1;
    ts4_word loc58[2];
    ts4_word loc50[1];
    ts4_word loc54[1];
    ts4_word t1;
    ts4_word t3;
    ts4_word t7;
    ts4_word t9;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t16;
    ts4_word t17;
    ts4_word t19;

    t1 = ts4_string_table_find_881EEC90((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc58[0]);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 24);
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)t1 == 0) {
        t3 = *(ts4_word *)h2;
        if ((ts4_word)t3 == 0) {
            ts4_ratio_counts_reset_881C5AA8((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28)), (ts4_word)1);
        }
        t7 = ts4_node_pool_alloc_8818F1D8((ts4_word)a0);
        if ((ts4_word)t7 != 0) {
            fn_8818EB10((ts4_word)t7, (ts4_word)a1);
            t9 = loc50[0];
            *(ts4_word *)((char *)(ts4_word)(t7) + 32) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(t7) + 48) = (ts4_word)0;
            *(volatile ts4_word *)((char *)(ts4_word)(t7) + 60) = (ts4_word)t9;
        }
        t11 = loc54[0];
        t12 = *(ts4_word *)h1;
        t13 = *(ts4_word *)h2;
        *(ts4_word *)h1 = (ts4_word)(t12 + 1);
        *(ts4_word *)((char *)(ts4_word)(t7) + 56) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((t11 << 2)) + t13));
        *(ts4_word *)((char *)(ts4_word)((t11 << 2)) + (*(ts4_word *)h2)) = (ts4_word)t7;
        t16 = *(ts4_word *)h1;
        t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        if ((ts4_word)t16 > (ts4_word)t17 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 52)) == 0) {
            t19 = fn_881F0388((ts4_word)a0, (ts4_word)t16);
            ts4_hashtable_rehash_881EF828((ts4_word)a0, (ts4_word)t19);
        }
        return (4 + t7);
    }
    return (t1 + 4);
}

/* Swing_DLL.xex 0x882805D8: if_call_seq u32@0x0, u32@0x4, u32@0x4, fn_88282218, ts4_destroy_owned_object, ts4_destroy_owned_object */
void fn_882805D8(ts4_word a0, ts4_word a1)
{
    ts4_word loc50[10];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    int t5;
    ts4_word t8;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
    loc50[0] = (ts4_word)0;
    loc50[1] = (ts4_word)0;
    loc50[2] = (ts4_word)0;
    loc50[3] = (ts4_word)0;
    loc50[4] = (ts4_word)0;
    loc50[5] = (ts4_word)0;
    loc50[6] = (ts4_word)0;
    loc50[7] = (ts4_word)0;
    *(unsigned char *)((char *)loc50 + 32) = (unsigned char)0;
    *(unsigned char *)((char *)loc50 + 33) = (unsigned char)0;
    *(unsigned char *)((char *)loc50 + 34) = (unsigned char)0;
    *(unsigned char *)((char *)loc50 + 35) = (unsigned char)0;
    if ((ts4_word)a1 < (ts4_word)((int)(t2 - t1) / (int)36)) {
        ts4_vector_erase_range_88280BA0((ts4_word)a0, (ts4_word)(((a1 + (a1 << 3)) << 2) + t1), (ts4_word)t2);
        return;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    fn_88282218((ts4_word)a0, (ts4_word)t3, (ts4_word)(a1 - ((int)(t3 - t1) / (int)36)), (ts4_word)(ts4_word)&loc50[0]);
    t5 = loc50[5];
    if ((ts4_word)t5 != 0) {
        ts4_destroy_owned_object((ts4_word)t5);
    }
    t8 = loc50[2];
    if ((ts4_word)t8 != 0) {
        ts4_destroy_owned_object((ts4_word)t8);
    }
}

/* Swing_DLL.xex 0x88383180: if_get u32@0x88, u32@0x4e4, u32@0x44, u32@0x20, u32@0x20, u32@0x74 */
ts4_word fn_88383180(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t31;
    ts4_word t32;
    ts4_word t33;
    ts4_word t34;
    ts4_word t37;
    int t41;
    unsigned char t44;
    ts4_word t45;
    ts4_word t52;
    ts4_word t53;
    int t5;
    ts4_word t6;
    ts4_word t7;
    int t14;
    unsigned char t17;
    ts4_word t18;
    ts4_word t25;
    ts4_word t26;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 136);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + (a2 << 2));
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 68);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 1252);
    h1 = (ts4_word)((char *)(ts4_word)(t3) + 156);
    if ((ts4_word)t4 == 0) {
        t31 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t3) + 152))) + 68);
        if (t31) {
            t32 = *(ts4_word *)((char *)(ts4_word)(t2) + 32);
            if ((ts4_word)t32 != 0) {
                t33 = *(ts4_word *)((char *)(ts4_word)(t3) + 32);
                if ((ts4_word)(t33 & 0x200) == 0) {
                    return 25;
                }
                t34 = *(ts4_word *)((char *)(ts4_word)(t31) + 116);
                ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t34))((ts4_word)(t31 + 28), (ts4_word)(*(ts4_word *)h1), (ts4_word)t32);
                t37 = *(ts4_word *)((char *)(ts4_word)(t3) + 48);
                ts4_call_seq_u32_off18c_883189A8((ts4_word)(a0 + 472), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)), (ts4_word)t37, (ts4_word)0);
                *(ts4_word *)((char *)(ts4_word)(a0) + 920) = (ts4_word)0;
                *(ts4_word *)((char *)(ts4_word)(a0) + 924) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 292));
                t41 = *(ts4_word *)((char *)(ts4_word)(t3) + 24);
                if ((int)t41 == 8 && (int)(*(ts4_word *)((char *)(ts4_word)(t3) + 28)) == 9) {
                    t44 = *(unsigned char *)((char *)(ts4_word)(t2) + 269);
                    if ((ts4_word)t44 != 0) {
                        t45 = *(ts4_word *)h1;
                        *(ts4_word *)((char *)(ts4_word)(t2) + 292) = (ts4_word)(*(ts4_word *)((*(ts4_word *)((char *)(ts4_word)(t31) + 36)) + (char *)(ts4_word)((t45 << 2))));
                    }
                    t52 = *(ts4_word *)((char *)(ts4_word)(t31) + 116);
                    t53 = *(ts4_word *)((char *)(ts4_word)(t2) + 32);
                    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t52))((ts4_word)(t31 + 28), (ts4_word)(*(ts4_word *)h1), (ts4_word)t53);
                }
                return 0;
            }
            return 33;
        }
        return 33;
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(t2) + 32);
    if ((ts4_word)t5 != 0) {
        t6 = *(ts4_word *)((char *)(ts4_word)(t3) + 32);
        if ((ts4_word)(t6 & 0x200) == 0) {
            return 25;
        }
        t7 = *(ts4_word *)((char *)(ts4_word)(t4) + 116);
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t7))((ts4_word)(t4 + 28), (ts4_word)(*(ts4_word *)h1), (ts4_word)t5);
        ts4_call_seq_u32_off18c_883189A8((ts4_word)(a0 + 472), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 48)), (ts4_word)0);
        *(ts4_word *)((char *)(ts4_word)(a0) + 920) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 924) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 292));
        t14 = *(ts4_word *)((char *)(ts4_word)(t3) + 24);
        if ((int)t14 == 8 && (int)(*(volatile ts4_word *)((char *)(ts4_word)(t3) + 28)) == 9) {
            t17 = *(unsigned char *)((char *)(ts4_word)(t2) + 269);
            if (t17) {
                t18 = *(ts4_word *)h1;
                *(ts4_word *)((char *)(ts4_word)(t2) + 292) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((t18 << 2)) + (*(ts4_word *)((char *)(ts4_word)(t4) + 36))));
            }
            t25 = *(ts4_word *)((char *)(ts4_word)(t4) + 116);
            t26 = *(ts4_word *)((char *)(ts4_word)(t2) + 32);
            ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t25))((ts4_word)(t4 + 28), (ts4_word)(*(ts4_word *)h1), (ts4_word)t26);
        }
        return 0;
    }
    return 33;
}

/* Swing_DLL.xex 0x8841C588: if_call_seq u8@0x10, u32@0x8, u32@0x0, fn_8841C428, u8@0x10, u32@0x0 */
void fn_8841C588(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    unsigned char t1;
    ts4_word t2;
    ts4_word t3;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 16);
    t1 = *(unsigned char *)h1;
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((int)(t2 - t3) != 0) {
            fn_8841C428((ts4_word)a0);
        }
    }
    *(unsigned char *)h1 = (unsigned char)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(a1 + a2);
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)((a1 + a2) + -32);
}

/* Swing_DLL.xex 0x88428708: loop_call_seq fn_88423730, u32@0x10, u32@0x8, u32@0x0, ts4_get_u32_off4_8841EAD0, fn_884284A8 */
ts4_word fn_88428708(int a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word lv2;
    int p10;
    int t3;
    int t4;
    ts4_word t5;
    ts4_word t11;
    ts4_word t8;

    lv2 = (ts4_word)a1;
    h1 = (ts4_word)(a0 + 8);
    do {
        t3 = fn_88423730((ts4_word)h1, (ts4_word)lv2);
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16);
        if ((int)t3 <= (int)t4) {
            t5 = *(volatile ts4_word *)((char *)(ts4_word)(h1) + 8);
            return (*(volatile ts4_word *)((*(volatile ts4_word *)((char *)(ts4_word)(h1) + 0)) + (char *)(ts4_word)((((t5 + t3) + 1) << 2))));
        }
        t8 = ts4_get_u32_off4_8841EAD0((ts4_word)lv2);
        p10 = (ts4_word)t8;
        lv2 = p10;
    } while ((ts4_word)p10 != 0);
    t11 = fn_884284A8((ts4_word)a0, (ts4_word)a1);
    return t11;
}

/* Swing_DLL.xex 0x8842AC78: if_addr lbl_88040148, ts4_if_call_seq_u32_off4_88428890, lbl_88040140, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off0_88428960, u8@0x0 */
ts4_word fn_8842AC78(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[2]; } frame;
    ts4_word p15;
    ts4_word p17;

    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t9;
    ts4_word t10;
    ts4_word t14;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)a1, (ts4_word)(ts4_word)lbl_88040148);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)a0, (ts4_word)(ts4_word)lbl_88040140);
    t3 = ts4_get_u32_off0_88428960((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc60[0]);
    t4 = *(volatile unsigned char *)((char *)(ts4_word)(t3) + 0);
    p17 = (ts4_word)t3;
    if ((ts4_word)t4 != 0) {
        t5 = ts4_get_u32_off0_88428960((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc58[0]);
        t6 = *(volatile unsigned char *)((char *)(ts4_word)(t5) + 0);
        p15 = (ts4_word)t5;
        if ((ts4_word)t6 != 0) {
            t7 = ts4_index_u64_array_at_field0_88428AB0((ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)0);
            t9 = ts4_get_u32_off0_8841EAC8((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t7) + 4)));
            t10 = ts4_strdup_tls_884214A8((ts4_word)t9);
            ((ts4_word (*)(ts4_word, ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0))) + 12))))((ts4_word)a2, (ts4_word)t10);
            t14 = ts4_get_u32_off0_88428998((ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)0);
            *(volatile ts4_word *)((char *)(ts4_word)(t14) + 0) = (ts4_word)t10;
            p15 = (ts4_word)t14;
        }
        p17 = (ts4_word)p15;
    }
    return p17;
}

/* Swing_DLL.xex 0x88433698: call_seq lbl_88042C70, ts4_if_call_seq_u32_off4_88428890, ts4_if_call_seq_u32_off4_88428890, ts4_call_seq_u32_off4_88428B48, u32@0x0, ts4_call_seq_u32_off4_88428B48 */
ts4_word fn_88433698(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[2]; ts4_word loc68[2]; ts4_word loc70[2]; ts4_word loc78[2]; } frame;
    ts4_word t213;
    ts4_word t113;
    ts4_word t3;
    ts4_word t5;
    ts4_word t7;
    ts4_word t9;
    ts4_word t11;
    ts4_word t13;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)a0, (ts4_word)(ts4_word)lbl_88042C70);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)a1, (ts4_word)(ts4_word)lbl_88042C70);
    t3 = ts4_call_seq_u32_off4_88428B48((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc50[0]);
    t213 = (*(ts4_word *)((char *)(ts4_word)(t3) + 0));
    frame.loc68[0] = (ts4_word)t213;
    t5 = ts4_call_seq_u32_off4_88428B48((ts4_word)(ts4_word)&frame.loc78[0], (ts4_word)(ts4_word)&frame.loc50[0]);
    frame.loc68[1] = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t5) + 4));
    t7 = ts4_call_seq_u32_off4_88428B48((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc58[0]);
    frame.loc60[0] = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
    t9 = ts4_call_seq_u32_off4_88428B48((ts4_word)(ts4_word)&frame.loc78[0], (ts4_word)(ts4_word)&frame.loc58[0]);
    t113 = (*(ts4_word *)((char *)(ts4_word)(t9) + 4));
    frame.loc60[1] = (ts4_word)t113;
    t11 = ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_word)lbl_88041928);
    t13 = ts4_call_seq_fn_88428B48_88433568((ts4_word)(ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&frame.loc78[0], (ts4_word)(ts4_word)&frame.loc68[0], (ts4_word)(ts4_word)lbl_88041928)), (ts4_word)t11, (ts4_word)a2);
    return t13;
}

/* Swing_DLL.xex 0x8848B1A8: if_call_seq u32@0x4, u32@0x8, u32@0x8, ts4_traced_t3_8848D568, u32@0x4, u16@0x1f4 */
ts4_word fn_8848B1A8(ts4_word a0, ts4_word a1, float f1, ts4_word a3)
{
    unsigned char b81;
    unsigned char b80;
    ts4_word p13;
    ts4_word p18;
    ts4_word p23;
    ts4_word p26;
    ts4_word p27;
    ts4_word loc50[12];
    ts4_word t1;
    ts4_word t2;
    float t3;
    ts4_word t4;
    ts4_word t6;
    unsigned short t7;
    ts4_word t10;
    unsigned short t11;
    ts4_word t12;
    ts4_word t14;
    ts4_word t15;
    unsigned char t16;
    unsigned char t21;
    ts4_word t25;
    ts4_word t20;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t3 = *(float *)((char *)(ts4_word)(a1) + 12);
    t4 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
    *(float *)((char *)loc50 + 24) = t3;
    *(float *)((char *)loc50 + 20) = f1;
    loc50[0] = (ts4_word)(t1 + 16);
    loc50[1] = (ts4_word)(t2 + 16);
    loc50[3] = (ts4_word)(a1 + 32);
    loc50[4] = (ts4_word)(a1 + 64);
    loc50[7] = (ts4_word)0;
    loc50[8] = (ts4_word)(a0 + 20);
    ts4_traced_t3_8848D568((ts4_word)t4, (ts4_word)(ts4_word)&loc50[0]);
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t7 = *(unsigned short *)((char *)(ts4_word)(t6) + 500);
    if ((ts4_word)t7 != 0) {
        ts4_traced_t2_8848C888((ts4_word)t6, (ts4_word)(ts4_word)&loc50[0]);
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t11 = *(unsigned short *)((char *)(ts4_word)(t10) + 500);
    p13 = (ts4_word)t10;
    if ((ts4_word)t11 != 0) {
        t12 = ts4_traced_t2_8848C888((ts4_word)t10, (ts4_word)(ts4_word)&loc50[0]);
        p13 = (ts4_word)t12;
    }
    t14 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t15 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t16 = *(unsigned char *)((char *)(ts4_word)(t14) + 216);
    b80 = (unsigned char)(!((ts4_word)t16 != 7) || ((ts4_word)t16 == 6));
    p18 = (ts4_word)b80;
    if ((int)((signed char)p18) != 0) {
        t21 = *(unsigned char *)((char *)(ts4_word)(t15) + 216);
        b81 = (unsigned char)(!((ts4_word)t21 != 7) || ((ts4_word)t21 == 6));
        p23 = (ts4_word)b81;
        p26 = (ts4_word)p13;
        if ((int)((signed char)p23) == 0) {
            t25 = fn_88540548((ts4_word)t4, (ts4_word)a1, (*(float *)((char *)loc50 + 20)), (ts4_word)a3);
            p26 = (ts4_word)t25;
        }
        p27 = (ts4_word)p26;
    } else {
        t20 = fn_88540548((ts4_word)t4, (ts4_word)a1, (*(float *)((char *)loc50 + 20)), (ts4_word)a3);
        p27 = (ts4_word)t20;
    }
    return p27;
}

/* Swing_DLL.xex 0x8854DD10: if_get u32@0x0, u32@0x0, u32@0x10, u32@0x0, u32@0xc, u32@0xc */
void fn_8854DD10(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p9;
    ts4_word p13;
    ts4_word t1;
    ts4_word t2;
    int t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t11;
    int t15;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0);
    t3 = *(volatile ts4_word *)((char *)(ts4_word)(a2) + 16);
    t4 = *(volatile ts4_word *)((char *)(ts4_word)(a2) + 0);
    t5 = *(volatile ts4_word *)((char *)(ts4_word)(t1) + 12);
    t6 = *(volatile ts4_word *)((char *)(ts4_word)(t2) + 12);
    if ((int)t3 != 0) {
        p9 = (ts4_word)(*(volatile unsigned char *)((char *)(ts4_word)((((t5 << 5) + t6) + t4)) + 4784));
    } else {
        p9 = (ts4_word)(*(volatile unsigned char *)((char *)(ts4_word)((((t5 << 5) + t6) + t4)) + 3760));
    }
    p13 = (ts4_word)(((*(volatile ts4_word *)((char *)(ts4_word)((((p9 + (p9 << 2)) << 4) + t4)) + 5872)) + -2) == 0);
    if ((int)p9 == 1) {
        t11 = *(volatile unsigned char *)((char *)(ts4_word)((((t5 + 13) << 5) + t6)) + t4);
        p13 = (ts4_word)(((signed char)(*(volatile unsigned char *)((char *)(ts4_word)((((t11 + 124) + ((t11 + 124) << 2)) << 2)) + t4))) != 0);
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)p13;
    if ((int)p13 != 0) {
        t15 = *(volatile ts4_word *)((char *)(ts4_word)(a2) + 16);
        if ((int)t15 != 0) {
            *(volatile ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)(*(volatile unsigned char *)((char *)(ts4_word)((((t6 << 5) + t5) + t4)) + 4784));
            return;
        }
        *(volatile ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)(*(volatile unsigned char *)((char *)(ts4_word)((((t6 << 5) + t5) + t4)) + 3760));
        return;
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)p9;
    return;
}
