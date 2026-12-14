/* Audio creation helpers. Publish the new object only on success. */
typedef unsigned long ts4_word;

extern char lbl_830080C4[];
extern char lbl_83531690[];
ts4_word fn_8316F128();
ts4_word fn_831F30D8();
ts4_word fn_831F5A78();
ts4_word ts4l_call_seq_fn_8320C1E0_831F3658();
ts4_word ts4l_call_seq_fn_8320C1E0_831F3A98();
ts4_word ts4l_call_seq_fn_8320C1E0_831F5910();
ts4_word ts4l_if_call_seq_u32_off2c_831F2FE8();
ts4_word ts4l_pool_release_831F2E18();
ts4_word ts4l_pool_release_831F3568();
ts4_word ts4l_pool_release_831F3B08();
ts4_word ts4l_pool_release_831F45E8();

/* Loader_DLL.xex 0x831F32F0: if_call_seq lbl_83531690, fn_8316F128, lbl_830080C4, u32@0x20, u32@0x0, u32@0x24 */
ts4_word fn_831F32F0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    int status;
    ts4_word p2;
    ts4_word t1;

    t1 = fn_8316F128((ts4_word)(ts4_word)lbl_83531690, (ts4_word)68, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 32) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_830080C4;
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
        status = fn_831F30D8((ts4_word)p2, (ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)p2;
        } else {
            ts4l_if_call_seq_u32_off2c_831F2FE8((ts4_word)p2);
            ts4l_pool_release_831F2E18((ts4_word)p2);
        }
    }
    return status;
}

/* Loader_DLL.xex 0x831F3838: if_addr lbl_83531690, fn_8316F128, ts4l_call_seq_fn_8320C1E0_831F3658, u32@0x0, u32@0x2c, vcall */
ts4_word fn_831F3838(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t10;

    t1 = fn_8316F128((ts4_word)(ts4_word)lbl_83531690, (ts4_word)156, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4l_call_seq_fn_8320C1E0_831F3658((ts4_word)t1, (ts4_word)a2, (ts4_word)a1, (ts4_word)a3);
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
            ts4l_pool_release_831F3568((ts4_word)t10);
        }
    }
    return status;
}

/* Loader_DLL.xex 0x831F3D18: if_addr lbl_83531690, fn_8316F128, ts4l_call_seq_fn_8320C1E0_831F3A98, u32@0x0, u32@0x30, vcall */
ts4_word fn_831F3D18(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t10;

    t1 = fn_8316F128((ts4_word)(ts4_word)lbl_83531690, (ts4_word)128, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4l_call_seq_fn_8320C1E0_831F3A98((ts4_word)t1, (ts4_word)a5);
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
            ts4l_pool_release_831F3B08((ts4_word)t10);
        }
    }
    return status;
}

/* Loader_DLL.xex 0x831F5FA0: if_addr lbl_83531690, fn_8316F128, ts4l_call_seq_fn_8320C1E0_831F5910, fn_831F5A78, u32@0x0, u32@0xc */
ts4_word fn_831F5FA0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    int status;
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t8;

    t1 = fn_8316F128((ts4_word)(ts4_word)lbl_83531690, (ts4_word)272, (ts4_word)((546766848) | 6), (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        t2 = ts4l_call_seq_fn_8320C1E0_831F5910((ts4_word)t1, (ts4_word)a1, (ts4_word)a5);
        p4 = (ts4_word)t2;
    } else {
        p4 = (ts4_word)0;
    }
    if (!p4) {
        status = 0x8007000E;
    } else {
        status = fn_831F5A78((ts4_word)p4, (ts4_word)a0, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4);
        if (status >= 0) {
            *(ts4_word *)((char *)(ts4_word)(a6) + 0) = (ts4_word)p4;
        } else {
            t8 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 0))) + 12))))((ts4_word)p4, (ts4_word)0);
            ts4l_pool_release_831F45E8((ts4_word)t8);
        }
    }
    return status;
}
