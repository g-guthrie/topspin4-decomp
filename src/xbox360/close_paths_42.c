/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88D26F54[];
ts4_word fn_881519D0();
ts4_word fn_8818EB10();
ts4_word fn_881F0388();
ts4_word fn_884B76C8();
ts4_word ts4_get_u32_off0_8841EAC8();
void ts4_hashtable_rehash_881EFE08();
ts4_word ts4_if_call_seq_u32_off0_884CCBB8();
ts4_word ts4_node_pool_alloc_8818F1D8();
ts4_word ts4_ratio_counts_reset_881C5AA8();
ts4_word ts4_string_table_find_881FBA58();

/* Swing_DLL.xex 0x881EE030: if_get ts4_string_table_find_881FBA58, u32@0x14, u32@0x14, u32@0x1c, ts4_ratio_counts_reset_881C5AA8, ts4_node_pool_alloc_8818F1D8 */
ts4_word fn_881EE030(ts4_word a0, ts4_word a1)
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
    ts4_word t12;
    ts4_word t13;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t20;
    ts4_word t21;
    ts4_word t23;

    t1 = ts4_string_table_find_881FBA58((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc58[0]);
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
            t9 = fn_881519D0();
            t12 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t9) + 0))) + 16))))((ts4_word)t9);
            t13 = loc50[0];
            *(ts4_word *)((char *)(ts4_word)(t7) + 4) = (ts4_word)(t12 + 16);
            *(ts4_word *)((char *)(ts4_word)(t7) + 12) = (ts4_word)t13;
        }
        t15 = loc54[0];
        t16 = *(ts4_word *)h1;
        t17 = *(ts4_word *)h2;
        *(ts4_word *)h1 = (ts4_word)(t16 + 1);
        *(ts4_word *)((char *)(ts4_word)(t7) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((t15 << 2)) + t17));
        *(ts4_word *)((char *)(ts4_word)((t15 << 2)) + (*(ts4_word *)h2)) = (ts4_word)t7;
        t20 = *(ts4_word *)h1;
        t21 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        if ((ts4_word)t20 > (ts4_word)t21 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 52)) == 0) {
            t23 = fn_881F0388((ts4_word)a0, (ts4_word)t20);
            ts4_hashtable_rehash_881EFE08((ts4_word)a0, (ts4_word)t23);
        }
        return (t7 + 4);
    }
    return (t1 + 4);
}

/* Swing_DLL.xex 0x884B7880: call_seq ts4_get_u32_off0_8841EAC8, ts4_if_call_seq_u32_off0_884CCBB8, lbl_88D26F54, fn_884B76C8 */
ts4_word fn_884B7880(int a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    struct { ts4_word loc50[4]; ts4_word loc60[6]; } frame;

    ts4_if_call_seq_u32_off0_884CCBB8((ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_get_u32_off0_8841EAC8((ts4_word)a2)), (ts4_word)a1, (ts4_word)a2);
    frame.loc50[1] = (ts4_word)1;
    frame.loc50[0] = (ts4_word)(ts4_word)&frame.loc60[0];
    fn_884B76C8((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)lbl_88D26F54, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)0);
    return a0;
}
