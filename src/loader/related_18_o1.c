/* Shared instruction families, checked with Xbox MSVC 16.00.10224.00.
   Function suffixes identify the target module's original addresses. */
typedef unsigned long ts4_word;

extern char lbl_83000AC8[];
ts4_word ts4_if_get_u32_off0_8342B158();
ts4_word ts4l_flush_pending_83423378();
ts4_word ts4l_if_tail_fn_83413AE8_8340D830();
ts4_word ts4l_import_NetDll_WSAStartup_83516BF8();
ts4_word ts4l_import_XamGetSystemVersion_835169B8();
ts4_word ts4l_import_XexGetModuleHandle_83517758();
ts4_word ts4l_import_XexGetProcedureAddress_83517748();

ts4_word fn_830FA930(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p8;
    ts4_word p10;
    ts4_word p14;
    ts4_word loc50[1];
    ts4_word loc54[1];
    ts4_word t1;
    ts4_word t3;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t4;
    ts4_word t2;
    ts4_word t13;
    ts4_word t12;

    loc50[0] = (ts4_word)0;
    t1 = ts4l_import_XamGetSystemVersion_835169B8();
    if ((ts4_word)t1 >= (ts4_word)((537526272) | 12800)) {
        t3 = ts4l_import_XexGetModuleHandle_83517758((ts4_word)(ts4_word)lbl_83000AC8, (ts4_word)(ts4_word)&loc54[0]);
        if ((int)t3 >= 0) {
            t5 = loc54[0];
            t6 = ts4l_import_XexGetProcedureAddress_83517748((ts4_word)t5, (ts4_word)36, (ts4_word)(ts4_word)&loc50[0]);
            t7 = loc50[0];
            loc50[0] = (ts4_word)((((t6) >> 31) + -1) & t7);
            p8 = (ts4_word)((((t6) >> 31) + -1) & t7);
        } else {
            t4 = loc50[0];
            p8 = (ts4_word)t4;
        }
        p10 = (ts4_word)p8;
    } else {
        t2 = loc50[0];
        p10 = (ts4_word)t2;
    }
    if ((ts4_word)p10 != 0) {
        t13 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))(p10))((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)((541982720) | 61696));
        p14 = (ts4_word)t13;
    } else {
        t12 = ts4l_import_NetDll_WSAStartup_83516BF8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        p14 = (ts4_word)t12;
    }
    return p14;
}

ts4_word fn_83423DF0(ts4_word a0)
{
    ts4_word t10;

    ts4l_flush_pending_83423378((ts4_word)a0);
    if ((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 16)) != 0) {
        ((ts4_word (*)(void *))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(((void *)((*(ts4_word *)((char *)(ts4_word)(a0) + 16))))) + 0))) + 8))))(((void *)((*(ts4_word *)((char *)(ts4_word)(a0) + 16)))));
    }
    if ((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)) != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)), (ts4_word)(612433920));
    }
    t10 = ts4_if_get_u32_off0_8342B158((ts4_word)a0);
    return t10;
}
