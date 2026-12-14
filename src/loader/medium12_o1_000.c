/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Loader_DLL.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_831BF348();
ts4_word fn_831BFF60();
ts4_word fn_831C7748();
ts4_word fn_83256430();
ts4_word fn_83257058();
ts4_word fn_83262268();
ts4_word ts4_fn_831FA288();
ts4_word ts4_tailcall_fn_8340D830_831BB278();
ts4_word ts4_tailcall_fn_8340D830_832522A8();
ts4_word ts4l_call_seq_u32_off1c_8326B2D8();
ts4_word ts4l_free_aligned_831BB398();
ts4_word ts4l_free_aligned_832523C8();
ts4_word ts4l_if_call_seq_u32_off0_8332DD50();

/* Loader_DLL.xex 0x831BB458: if_call_seq ts4_fn_831FA288, u32@0x164, ts4_tailcall_fn_8340D830_831BB278, u32@0x164, u32@0x168, ts4_tailcall_fn_8340D830_831BB278 */
void ts4l_if_call_seq_ts4_fn_831FA288_831BB458(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t16;
    ts4_word t19;
    ts4_word t22;
    ts4_word t26;
    ts4_word t29;
    ts4_word t32;
    ts4_word t35;
    ts4_word t38;
    ts4_word t41;
    ts4_word t44;
    ts4_word t47;
    int t50;
    ts4_word t53;
    ts4_word t56;
    ts4_word t59;
    ts4_word t62;
    ts4_word t65;
    ts4_word t68;
    ts4_word t71;
    ts4_word t74;

    if ((ts4_word)a0 != 0) {
        ts4_fn_831FA288((ts4_word)(a0 + 664));
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 356);
        if ((ts4_word)t2 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a0) + 356) = (ts4_word)0;
        }
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 360);
        if ((ts4_word)t5 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t5);
            *(ts4_word *)((char *)(ts4_word)(a0) + 360) = (ts4_word)0;
        }
        ts4l_free_aligned_831BB398((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 364)));
        ts4l_free_aligned_831BB398((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 368)));
        ts4l_free_aligned_831BB398((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 324)));
        ts4l_free_aligned_831BB398((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 328)));
        t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 436);
        if ((ts4_word)t16 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t16);
            *(ts4_word *)((char *)(ts4_word)(a0) + 436) = (ts4_word)0;
        }
        t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 340);
        *(ts4_word *)((char *)(ts4_word)(a0) + 432) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 428) = (ts4_word)0;
        if ((ts4_word)t19 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t19);
            *(ts4_word *)((char *)(ts4_word)(a0) + 340) = (ts4_word)0;
        }
        t22 = *(ts4_word *)((char *)(ts4_word)(a0) + 344);
        if ((ts4_word)t22 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t22);
            *(ts4_word *)((char *)(ts4_word)(a0) + 344) = (ts4_word)0;
        }
        fn_831BF348((ts4_word)a0);
        t26 = *(ts4_word *)((char *)(ts4_word)(a0) + 352);
        if ((ts4_word)t26 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t26);
            *(ts4_word *)((char *)(ts4_word)(a0) + 352) = (ts4_word)0;
        }
        t29 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
        if ((ts4_word)t29 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t29);
            *(ts4_word *)((char *)(ts4_word)(a0) + 332) = (ts4_word)0;
        }
        t32 = *(ts4_word *)((char *)(ts4_word)(a0) + 336);
        if ((ts4_word)t32 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t32);
            *(ts4_word *)((char *)(ts4_word)(a0) + 336) = (ts4_word)0;
        }
        t35 = *(ts4_word *)((char *)(ts4_word)(a0) + 412);
        if ((ts4_word)t35 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t35);
            *(ts4_word *)((char *)(ts4_word)(a0) + 412) = (ts4_word)0;
        }
        t38 = *(ts4_word *)((char *)(ts4_word)(a0) + 416);
        if ((ts4_word)t38 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t38);
            *(ts4_word *)((char *)(ts4_word)(a0) + 416) = (ts4_word)0;
        }
        t41 = *(ts4_word *)((char *)(ts4_word)(a0) + 420);
        if ((ts4_word)t41 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t41);
            *(ts4_word *)((char *)(ts4_word)(a0) + 420) = (ts4_word)0;
        }
        t44 = *(ts4_word *)((char *)(ts4_word)(a0) + 424);
        if ((ts4_word)t44 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t44);
            *(ts4_word *)((char *)(ts4_word)(a0) + 424) = (ts4_word)0;
        }
        t47 = *(ts4_word *)((char *)(ts4_word)(a0) + 316);
        if ((ts4_word)t47 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t47);
            *(ts4_word *)((char *)(ts4_word)(a0) + 316) = (ts4_word)0;
        }
        t50 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
        if ((int)t50 > 2) {
            fn_831BFF60((ts4_word)a0);
        }
        t53 = *(ts4_word *)((char *)(ts4_word)(a0) + 552);
        if ((ts4_word)t53 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t53);
            *(ts4_word *)((char *)(ts4_word)(a0) + 552) = (ts4_word)0;
        }
        t56 = *(ts4_word *)((char *)(ts4_word)(a0) + 556);
        if ((ts4_word)t56 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t56);
            *(ts4_word *)((char *)(ts4_word)(a0) + 556) = (ts4_word)0;
        }
        t59 = *(ts4_word *)((char *)(ts4_word)(a0) + 560);
        if ((ts4_word)t59 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t59);
            *(ts4_word *)((char *)(ts4_word)(a0) + 560) = (ts4_word)0;
        }
        t62 = *(ts4_word *)((char *)(ts4_word)(a0) + 564);
        if ((ts4_word)t62 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t62);
            *(ts4_word *)((char *)(ts4_word)(a0) + 564) = (ts4_word)0;
        }
        t65 = *(ts4_word *)((char *)(ts4_word)(a0) + 568);
        if ((ts4_word)t65 != 0) {
            fn_831C7748((ts4_word)t65);
        }
        t68 = *(ts4_word *)((char *)(ts4_word)(a0) + 568);
        if ((ts4_word)t68 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t68);
            *(ts4_word *)((char *)(ts4_word)(a0) + 568) = (ts4_word)0;
        }
        t71 = *(ts4_word *)((char *)(ts4_word)(a0) + 584);
        if ((ts4_word)t71 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t71);
            *(ts4_word *)((char *)(ts4_word)(a0) + 584) = (ts4_word)0;
        }
        t74 = *(ts4_word *)((char *)(ts4_word)(a0) + 740);
        if ((ts4_word)t74 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t74);
            *(ts4_word *)((char *)(ts4_word)(a0) + 740) = (ts4_word)0;
        }
        ts4_tailcall_fn_8340D830_831BB278((ts4_word)a0);
    }
    return;
}

/* Loader_DLL.xex 0x83252488: if_call_seq ts4l_call_seq_u32_off1c_8326B2D8, u32@0x164, ts4_tailcall_fn_8340D830_832522A8, u32@0x164, u32@0x168, ts4_tailcall_fn_8340D830_832522A8 */
void ts4l_if_call_seq_ts4l_call_seq_u32_off1c_8326B2D8_83252488(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t16;
    ts4_word t19;
    ts4_word t22;
    ts4_word t26;
    ts4_word t29;
    ts4_word t32;
    ts4_word t35;
    ts4_word t38;
    ts4_word t41;
    ts4_word t44;
    ts4_word t47;
    int t50;
    ts4_word t53;
    ts4_word t56;
    ts4_word t59;
    ts4_word t62;
    ts4_word t65;
    ts4_word t68;
    ts4_word t71;
    ts4_word t74;

    if ((ts4_word)a0 != 0) {
        ts4l_call_seq_u32_off1c_8326B2D8((ts4_word)(a0 + 664));
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 356);
        if ((ts4_word)t2 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a0) + 356) = (ts4_word)0;
        }
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 360);
        if ((ts4_word)t5 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t5);
            *(ts4_word *)((char *)(ts4_word)(a0) + 360) = (ts4_word)0;
        }
        ts4l_free_aligned_832523C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 364)));
        ts4l_free_aligned_832523C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 368)));
        ts4l_free_aligned_832523C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 324)));
        ts4l_free_aligned_832523C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 328)));
        t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 436);
        if ((ts4_word)t16 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t16);
            *(ts4_word *)((char *)(ts4_word)(a0) + 436) = (ts4_word)0;
        }
        t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 340);
        *(ts4_word *)((char *)(ts4_word)(a0) + 432) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 428) = (ts4_word)0;
        if ((ts4_word)t19 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t19);
            *(ts4_word *)((char *)(ts4_word)(a0) + 340) = (ts4_word)0;
        }
        t22 = *(ts4_word *)((char *)(ts4_word)(a0) + 344);
        if ((ts4_word)t22 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t22);
            *(ts4_word *)((char *)(ts4_word)(a0) + 344) = (ts4_word)0;
        }
        fn_83256430((ts4_word)a0);
        t26 = *(ts4_word *)((char *)(ts4_word)(a0) + 352);
        if ((ts4_word)t26 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t26);
            *(ts4_word *)((char *)(ts4_word)(a0) + 352) = (ts4_word)0;
        }
        t29 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
        if ((ts4_word)t29 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t29);
            *(ts4_word *)((char *)(ts4_word)(a0) + 332) = (ts4_word)0;
        }
        t32 = *(ts4_word *)((char *)(ts4_word)(a0) + 336);
        if ((ts4_word)t32 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t32);
            *(ts4_word *)((char *)(ts4_word)(a0) + 336) = (ts4_word)0;
        }
        t35 = *(ts4_word *)((char *)(ts4_word)(a0) + 412);
        if ((ts4_word)t35 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t35);
            *(ts4_word *)((char *)(ts4_word)(a0) + 412) = (ts4_word)0;
        }
        t38 = *(ts4_word *)((char *)(ts4_word)(a0) + 416);
        if ((ts4_word)t38 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t38);
            *(ts4_word *)((char *)(ts4_word)(a0) + 416) = (ts4_word)0;
        }
        t41 = *(ts4_word *)((char *)(ts4_word)(a0) + 420);
        if ((ts4_word)t41 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t41);
            *(ts4_word *)((char *)(ts4_word)(a0) + 420) = (ts4_word)0;
        }
        t44 = *(ts4_word *)((char *)(ts4_word)(a0) + 424);
        if ((ts4_word)t44 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t44);
            *(ts4_word *)((char *)(ts4_word)(a0) + 424) = (ts4_word)0;
        }
        t47 = *(ts4_word *)((char *)(ts4_word)(a0) + 316);
        if ((ts4_word)t47 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t47);
            *(ts4_word *)((char *)(ts4_word)(a0) + 316) = (ts4_word)0;
        }
        t50 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
        if ((int)t50 > 2) {
            fn_83257058((ts4_word)a0);
        }
        t53 = *(ts4_word *)((char *)(ts4_word)(a0) + 552);
        if ((ts4_word)t53 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t53);
            *(ts4_word *)((char *)(ts4_word)(a0) + 552) = (ts4_word)0;
        }
        t56 = *(ts4_word *)((char *)(ts4_word)(a0) + 556);
        if ((ts4_word)t56 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t56);
            *(ts4_word *)((char *)(ts4_word)(a0) + 556) = (ts4_word)0;
        }
        t59 = *(ts4_word *)((char *)(ts4_word)(a0) + 560);
        if ((ts4_word)t59 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t59);
            *(ts4_word *)((char *)(ts4_word)(a0) + 560) = (ts4_word)0;
        }
        t62 = *(ts4_word *)((char *)(ts4_word)(a0) + 564);
        if ((ts4_word)t62 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t62);
            *(ts4_word *)((char *)(ts4_word)(a0) + 564) = (ts4_word)0;
        }
        t65 = *(ts4_word *)((char *)(ts4_word)(a0) + 568);
        if ((ts4_word)t65 != 0) {
            fn_83262268((ts4_word)t65);
        }
        t68 = *(ts4_word *)((char *)(ts4_word)(a0) + 568);
        if ((ts4_word)t68 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t68);
            *(ts4_word *)((char *)(ts4_word)(a0) + 568) = (ts4_word)0;
        }
        t71 = *(ts4_word *)((char *)(ts4_word)(a0) + 584);
        if ((ts4_word)t71 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t71);
            *(ts4_word *)((char *)(ts4_word)(a0) + 584) = (ts4_word)0;
        }
        t74 = *(ts4_word *)((char *)(ts4_word)(a0) + 740);
        if ((ts4_word)t74 != 0) {
            ts4_tailcall_fn_8340D830_832522A8((ts4_word)t74);
            *(ts4_word *)((char *)(ts4_word)(a0) + 740) = (ts4_word)0;
        }
        ts4_tailcall_fn_8340D830_832522A8((ts4_word)a0);
    }
    return;
}

/* Loader_DLL.xex 0x83285288: if_call_seq ts4l_if_call_seq_u32_off0_8332DD50, ts4l_if_call_seq_u32_off0_8332DD50, ts4l_if_call_seq_u32_off0_8332DD50, ts4l_if_call_seq_u32_off0_8332DD50, ts4l_if_call_seq_u32_off0_8332DD50, ts4l_if_call_seq_u32_off0_8332DD50 */
ts4_word ts4l_if_call_seq_ts4l_if_call_seq_u32_off0_8332DD50_83285288(ts4_word a0)
{
    int t25;
    ts4_word t88;

    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 1992));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2004));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2120));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2132));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2148));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2160));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2172));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2284));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2296));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2308));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2320));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2332));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2344));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2356));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2368));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2444));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2456));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2468));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2484));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2496));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2508));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2524));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2536));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2548));
    t25 = *(ts4_word *)((char *)(ts4_word)(a0) + 15536);
    if ((int)t25 == 7) {
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20788));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20800));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20812));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20824));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20852));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20864));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20876));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 20888));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21008));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21020));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21032));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21044));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21056));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21068));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21080));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21092));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21104));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21116));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21128));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21140));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21152));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21164));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21176));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21188));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21200));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21212));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21224));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21236));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21248));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21260));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21272));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21284));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21296));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21308));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21320));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21332));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21344));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21356));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21368));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21380));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21392));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21404));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21416));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21428));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21440));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21452));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21464));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21476));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21488));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21500));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21512));
        ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 21524));
    }
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2044));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2056));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2068));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2080));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2184));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2196));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2208));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2220));
    ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2432));
    t88 = ts4l_if_call_seq_u32_off0_8332DD50((ts4_word)a0, (ts4_word)(a0 + 2256));
    return t88;
}
