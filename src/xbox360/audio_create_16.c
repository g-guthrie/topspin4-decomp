/* Audio creation helpers. Publish the new object only on success. */
typedef unsigned long ts4_word;

extern char lbl_88091790[];
extern char lbl_88D2F130[];
ts4_word fn_88593C30();
ts4_word fn_885CE188();
ts4_word fn_885D0278();
ts4_word ts4_call_seq_fn_885D9C48_885CE5E8();
ts4_word ts4_call_seq_fn_885D9C48_885CE9A0();
ts4_word ts4_call_seq_fn_885D9C48_885D0110();
ts4_word ts4_if_call_seq_u32_off2c_885CE120();
ts4_word ts4_pool_free_885B72F0();

/* Swing_DLL.xex 0x885CE3A0: if_call_seq lbl_88D2F130, fn_88593C30, lbl_88091790, u32@0x20, u32@0x0, u32@0x24 */
ts4_word fn_885CE3A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    int status;
    ts4_word p2;
    ts4_word t1;

    t1 = fn_88593C30((ts4_word)(ts4_word)lbl_88D2F130, (ts4_word)68, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 32) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_88091790;
        *(ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 40) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 44) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 48) = (ts4_word)((2147418112) | 65535);
        *(ts4_word *)((char *)(ts4_word)(t1) + 52) = (ts4_word)0;
        p2 = (ts4_word)t1;
    } else {
        p2 = (ts4_word)0;
    }
    if (!p2) {
        status = 0x8007000E;
    } else {
        status = fn_885CE188((ts4_word)p2, (ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)p2;
        } else {
            ts4_if_call_seq_u32_off2c_885CE120((ts4_word)p2);
            ts4_pool_free_885B72F0((ts4_word)p2);
        }
    }
    return status;
}

/* Swing_DLL.xex 0x885CE740: if_addr lbl_88D2F130, fn_88593C30, ts4_call_seq_fn_885D9C48_885CE5E8, u32@0x0, u32@0x2c, vcall */
ts4_word fn_885CE740(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t10;

    t1 = fn_88593C30((ts4_word)(ts4_word)lbl_88D2F130, (ts4_word)156, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4_call_seq_fn_885D9C48_885CE5E8((ts4_word)t1, (ts4_word)a2, (ts4_word)a1, (ts4_word)a3);
        p4 = (ts4_word)t2;
    } else {
        p4 = (ts4_word)0;
    }
    if (!p4) {
        status = 0x8007000E;
    } else {
        status = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 44))))((ts4_word)p4, (ts4_word)a0);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)p4;
        } else {
            t10 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 12))))((ts4_word)p4, (ts4_word)0);
            ts4_pool_free_885B72F0((ts4_word)t10);
        }
    }
    return status;
}

/* Swing_DLL.xex 0x885CEAC0: if_addr lbl_88D2F130, fn_88593C30, ts4_call_seq_fn_885D9C48_885CE9A0, u32@0x0, u32@0x30, vcall */
ts4_word fn_885CEAC0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t10;

    t1 = fn_88593C30((ts4_word)(ts4_word)lbl_88D2F130, (ts4_word)128, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4_call_seq_fn_885D9C48_885CE9A0((ts4_word)t1, (ts4_word)a5);
        p4 = (ts4_word)t2;
    } else {
        p4 = (ts4_word)0;
    }
    if (!p4) {
        status = 0x8007000E;
    } else {
        status = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 48))))((ts4_word)p4, (ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a6) + 0) = (ts4_word)p4;
        } else {
            t10 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 12))))((ts4_word)p4, (ts4_word)0);
            ts4_pool_free_885B72F0((ts4_word)t10);
        }
    }
    return status;
}

/* Swing_DLL.xex 0x885D07A0: if_addr lbl_88D2F130, fn_88593C30, ts4_call_seq_fn_885D9C48_885D0110, fn_885D0278, u32@0x0, u32@0xc */
ts4_word fn_885D07A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t8;

    t1 = fn_88593C30((ts4_word)(ts4_word)lbl_88D2F130, (ts4_word)272, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4_call_seq_fn_885D9C48_885D0110((ts4_word)t1, (ts4_word)a1, (ts4_word)a5);
        p4 = (ts4_word)t2;
    } else {
        p4 = (ts4_word)0;
    }
    if (!p4) {
        status = 0x8007000E;
    } else {
        status = fn_885D0278((ts4_word)p4, (ts4_word)a0, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a6) + 0) = (ts4_word)p4;
        } else {
            t8 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 12))))((ts4_word)p4, (ts4_word)0);
            ts4_pool_free_885B72F0((ts4_word)t8);
        }
    }
    return status;
}
