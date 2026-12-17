/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_83233D10();
ts4_word ts4l_call_seq_u32_off0_83233D68();

/* Loader_DLL.xex 0x83235C40: if_call_seq u32@0x40, fn_83233D10, u32@0x0, u32@0x0, u32@0x40, ts4l_call_seq_u32_off0_83233D68 */
ts4_word fn_83235C40(ts4_word a0)
{
    ts4_word t954;
    ts4_word h3;
    ts4_word h2;
    int t754;
    ts4_word t654;
    ts4_word t554;
    ts4_word t354;
    ts4_word t454;
    ts4_word t254;
    ts4_word t154;
    ts4_word h1;
    ts4_word p57;
    ts4_word p59;
    ts4_word loc54[1];
    int t2;
    ts4_word loc50[1];
    ts4_word t16;
    ts4_word t19;
    int t34;
    ts4_word t50;
    ts4_word t52;
    int t53;
    ts4_word t54;
    ts4_word t35;
    ts4_word t44;
    ts4_word t20;
    ts4_word t22;
    ts4_word t29;
    ts4_word t3;
    ts4_word t12;

    loc50[0] = (ts4_word)0;
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 64);
    loc54[0] = (ts4_word)0;
    t954 = (*(ts4_word *)h1);
    h2 = (ts4_word)(68 + (char *)(ts4_word)(a0));
    t2 = fn_83233D10((ts4_word)t954, (ts4_word)3, (ts4_word)24, (ts4_word)(ts4_word)&loc50[0]);
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 72);
    if (0 <= (int)t2) {
        t16 = loc50[0];
        t19 = fn_83233D10((ts4_word)(*(ts4_word *)h1), (ts4_word)3, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 52)), (ts4_word)t16);
        if (!((int)t19 >= 0)) {
            t20 = loc50[0];
            if ((ts4_word)t20 != 0) {
                t22 = *(ts4_word *)((char *)(ts4_word)(t20) + 0);
                if (0 != (ts4_word)t22) {
                    ts4l_call_seq_u32_off0_83233D68((ts4_word)(*(ts4_word *)h1), (ts4_word)3, (ts4_word)t20);
                }
                ts4l_call_seq_u32_off0_83233D68((ts4_word)(*(ts4_word *)h1), (ts4_word)3, (ts4_word)(ts4_word)&loc50[0]);
            }
            t29 = loc54[0];
            if ((ts4_word)t29 != 0) {
                ts4l_call_seq_u32_off0_83233D68((ts4_word)(*(ts4_word *)h1), (ts4_word)3, (ts4_word)(ts4_word)&loc54[0]);
            }
            p57 = (ts4_word)t19;
        } else {
            t454 = (*(ts4_word *)h1);
            t34 = fn_83233D10((ts4_word)t454, (ts4_word)3, (ts4_word)8, (ts4_word)(ts4_word)&loc54[0]);
            if ((int)t34 >= 0) {
                *(ts4_word *)((char *)(ts4_word)((loc50[0])) + 20) = (ts4_word)(loc54[0]);
                t50 = loc54[0];
                *(ts4_word *)((char *)(ts4_word)(t50) + 0) = (ts4_word)a0;
                t52 = loc54[0];
                *(ts4_word *)((char *)(ts4_word)(t52) + 4) = (ts4_word)(*(ts4_word *)h2);
                t53 = loc50[0];
                t54 = *(ts4_word *)h3;
                *(ts4_word *)h2 = (ts4_word)t53;
                *(volatile ts4_word *)h3 = (ts4_word)(t54 + 1);
            } else {
                t35 = loc50[0];
                if (t35) {
                    if ((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t35) + 0)) != 0) {
                        ts4l_call_seq_u32_off0_83233D68((ts4_word)(*(ts4_word *)h1), (ts4_word)3, (ts4_word)t35);
                    }
                    t654 = (*(ts4_word *)h1);
                    ts4l_call_seq_u32_off0_83233D68((ts4_word)t654, (ts4_word)3, (ts4_word)(ts4_word)&loc50[0]);
                }
                t44 = loc54[0];
                if (t44) {
                    t554 = (*(ts4_word *)h1);
                    ts4l_call_seq_u32_off0_83233D68((ts4_word)t554, (ts4_word)3, (ts4_word)(ts4_word)&loc54[0]);
                }
            }
            p57 = (ts4_word)t34;
        }
        p59 = (ts4_word)p57;
    } else {
        t3 = loc50[0];
        if (0 != (ts4_word)t3) {
            if (0 != (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t3) + 0))) {
                t754 = (*(volatile ts4_word *)h1);
                ts4l_call_seq_u32_off0_83233D68((ts4_word)t754, (ts4_word)3, (ts4_word)t3);
            }
            t154 = (*(volatile ts4_word *)h1);
            ts4l_call_seq_u32_off0_83233D68((ts4_word)t154, (ts4_word)3, (ts4_word)(ts4_word)&loc50[0]);
        }
        t12 = loc54[0];
        if ((ts4_word)t12 != 0) {
            t354 = ((*(ts4_word *)h1));
            t254 = t354;
            ts4l_call_seq_u32_off0_83233D68((ts4_word)t254, (ts4_word)3, (ts4_word)(ts4_word)&loc54[0]);
        }
        p59 = (ts4_word)t2;
    }
    return p59;
}
