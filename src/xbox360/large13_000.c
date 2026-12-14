/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Swing_DLL.xex, Xbox 360,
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
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;

extern char lbl_880F2D38[];
extern char lbl_880F2DA8[];
extern char lbl_880F2E18[];
extern char lbl_880F2E88[];
extern char lbl_880F2EF8[];
extern char lbl_880F2F88[];
extern char lbl_880F3018[];
extern char lbl_88D45AD4[];
extern char lbl_88D45B38[];
ts4_word fn_88723BE0();
ts4_word fn_8872CD50();
ts4_word fn_8873C048();
ts4_word ts4_ctor_avec_8872CDE0();
ts4_word ts4_ctor_hashed_vec_owner_88723C70();
ts4_word ts4_ctor_hashed_vec_singleton_88723B58();
ts4_word ts4_node_dispatch_with_target_88613268();

/* Swing_DLL.xex 0x88751100: if_get u32@0x0, u32@lbl_88D45AD4, u32@lbl_88D45AD4, u32@lbl_88D45AD4, u32@lbl_88D45AD4, u32@lbl_88D45AD4 */
ts4_word ts4_if_get_u32_off0_88751100(ts4_word a0, ts4_word a1, ts4_args3 sp2)
{
    ts4_word p12;
    ts4_word p17;
    ts4_word p22;
    ts4_word p26;
    ts4_word p31;
    ts4_word p36;
    ts4_word p40;
    ts4_word p45;
    ts4_word p50;
    ts4_word p54;
    ts4_word p59;
    ts4_word p64;
    ts4_word p68;
    ts4_word p73;
    ts4_word p78;
    ts4_word p82;
    ts4_word p87;
    ts4_word p92;
    ts4_word p96;
    ts4_word p101;
    ts4_word p106;
    ts4_word t1;
    ts4_word t93;
    ts4_word t99;
    ts4_word t102;
    ts4_word t105;
    ts4_word t79;
    ts4_word t85;
    ts4_word t88;
    ts4_word t91;
    ts4_word t65;
    ts4_word t71;
    ts4_word t74;
    ts4_word t77;
    ts4_word t51;
    ts4_word t57;
    ts4_word t60;
    ts4_word t63;
    ts4_word t37;
    ts4_word t43;
    ts4_word t46;
    ts4_word t49;
    ts4_word t23;
    ts4_word t29;
    ts4_word t32;
    ts4_word t35;
    ts4_word t9;
    ts4_word t15;
    ts4_word t18;
    ts4_word t21;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0);
    if ((ts4_word)t1 == (ts4_word)((2357657600) | 11052)) {
        t93 = *(volatile ts4_word *)lbl_88D45AD4;
        p96 = (ts4_word)0;
        if ((ts4_word)t93 != 0) {
            p96 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t93) + ((65536) | 22144)));
        }
        t99 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)148, (ts4_word)4, (ts4_word)p96, (ts4_word)2);
        if ((ts4_word)t99 != 0) {
            ts4_ctor_hashed_vec_owner_88723C70((ts4_word)t99);
            *(volatile ts4_word *)((char *)(ts4_word)(t99) + 0) = (ts4_word)(ts4_word)lbl_880F2D38;
            p101 = (ts4_word)t99;
        } else {
            p101 = (ts4_word)0;
        }
        t102 = *(volatile ts4_word *)((char *)(ts4_word)(p101) + 0);
        (void)sp2.w[2];
        t105 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t102) + 4))))((ts4_word)p101, sp2);
        p106 = (ts4_word)t105;
    } else {
        if ((ts4_word)t1 == (ts4_word)((2636054528) | 59543)) {
            t79 = *(volatile ts4_word *)lbl_88D45AD4;
            p82 = (ts4_word)0;
            if ((ts4_word)t79 != 0) {
                p82 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t79) + ((65536) | 22144)));
            }
            t85 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)176, (ts4_word)4, (ts4_word)p82, (ts4_word)2);
            if ((ts4_word)t85 != 0) {
                fn_88723BE0((ts4_word)t85);
                *(volatile ts4_word *)((char *)(ts4_word)(t85) + 0) = (ts4_word)(ts4_word)lbl_880F2DA8;
                p87 = (ts4_word)t85;
            } else {
                p87 = (ts4_word)0;
            }
            t88 = *(volatile ts4_word *)((char *)(ts4_word)(p87) + 0);
            (void)sp2.w[2];
            t91 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t88) + 4))))((ts4_word)p87, sp2);
            p92 = (ts4_word)t91;
        } else {
            if ((ts4_word)t1 == (ts4_word)((1541210112) | 54638)) {
                t65 = *(volatile ts4_word *)lbl_88D45AD4;
                p68 = (ts4_word)0;
                if ((ts4_word)t65 != 0) {
                    p68 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t65) + ((65536) | 22144)));
                }
                t71 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)148, (ts4_word)4, (ts4_word)p68, (ts4_word)2);
                if ((ts4_word)t71 != 0) {
                    ts4_ctor_hashed_vec_singleton_88723B58((ts4_word)t71);
                    *(volatile ts4_word *)((char *)(ts4_word)(t71) + 0) = (ts4_word)(ts4_word)lbl_880F2E18;
                    p73 = (ts4_word)t71;
                } else {
                    p73 = (ts4_word)0;
                }
                t74 = *(volatile ts4_word *)((char *)(ts4_word)(p73) + 0);
                (void)sp2.w[2];
                t77 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t74) + 4))))((ts4_word)p73, sp2);
                p78 = (ts4_word)t77;
            } else {
                if ((ts4_word)t1 == (ts4_word)((1035730944) | 3221)) {
                    t51 = *(volatile ts4_word *)lbl_88D45AD4;
                    p54 = (ts4_word)0;
                    if ((ts4_word)t51 != 0) {
                        p54 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t51) + ((65536) | 22144)));
                    }
                    t57 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)368, (ts4_word)16, (ts4_word)p54, (ts4_word)2);
                    if ((ts4_word)t57 != 0) {
                        fn_8873C048((ts4_word)t57);
                        *(volatile ts4_word *)((char *)(ts4_word)(t57) + 0) = (ts4_word)(ts4_word)lbl_880F2E88;
                        p59 = (ts4_word)t57;
                    } else {
                        p59 = (ts4_word)0;
                    }
                    t60 = *(volatile ts4_word *)((char *)(ts4_word)(p59) + 0);
                    (void)sp2.w[2];
                    t63 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t60) + 4))))((ts4_word)p59, sp2);
                    p64 = (ts4_word)t63;
                } else {
                    if ((ts4_word)t1 == (ts4_word)((3282370560) | 50481)) {
                        t37 = *(volatile ts4_word *)lbl_88D45AD4;
                        p40 = (ts4_word)0;
                        if ((ts4_word)t37 != 0) {
                            p40 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t37) + ((65536) | 22144)));
                        }
                        t43 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)152, (ts4_word)4, (ts4_word)p40, (ts4_word)2);
                        if ((ts4_word)t43 != 0) {
                            ts4_ctor_avec_8872CDE0((ts4_word)t43);
                            *(volatile ts4_word *)((char *)(ts4_word)(t43) + 0) = (ts4_word)(ts4_word)lbl_880F2EF8;
                            p45 = (ts4_word)t43;
                        } else {
                            p45 = (ts4_word)0;
                        }
                        t46 = *(volatile ts4_word *)((char *)(ts4_word)(p45) + 0);
                        (void)sp2.w[2];
                        t49 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t46) + 4))))((ts4_word)p45, sp2);
                        p50 = (ts4_word)t49;
                    } else {
                        if ((ts4_word)t1 == (ts4_word)((3716808704) | 41223)) {
                            t23 = *(volatile ts4_word *)lbl_88D45AD4;
                            p26 = (ts4_word)0;
                            if ((ts4_word)t23 != 0) {
                                p26 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t23) + ((65536) | 22144)));
                            }
                            t29 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)152, (ts4_word)4, (ts4_word)p26, (ts4_word)2);
                            if ((ts4_word)t29 != 0) {
                                ts4_ctor_avec_8872CDE0((ts4_word)t29);
                                *(volatile ts4_word *)((char *)(ts4_word)(t29) + 8) = (ts4_word)((2162688) | 7955);
                                *(volatile ts4_word *)((char *)(ts4_word)(t29) + 0) = (ts4_word)(ts4_word)lbl_880F2F88;
                                p31 = (ts4_word)t29;
                            } else {
                                p31 = (ts4_word)0;
                            }
                            t32 = *(volatile ts4_word *)((char *)(ts4_word)(p31) + 0);
                            (void)sp2.w[2];
                            t35 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t32) + 4))))((ts4_word)p31, sp2);
                            p36 = (ts4_word)t35;
                        } else {
                            p22 = (ts4_word)a0;
                            if ((ts4_word)t1 == (ts4_word)((3400138752) | 32488)) {
                                t9 = *(volatile ts4_word *)lbl_88D45AD4;
                                p12 = (ts4_word)0;
                                if ((ts4_word)t9 != 0) {
                                    p12 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t9) + ((65536) | 22144)));
                                }
                                t15 = ts4_node_dispatch_with_target_88613268((ts4_word)(*(volatile ts4_word *)lbl_88D45B38), (ts4_word)164, (ts4_word)4, (ts4_word)p12, (ts4_word)2);
                                if ((ts4_word)t15 != 0) {
                                    fn_8872CD50((ts4_word)t15);
                                    *(volatile ts4_word *)((char *)(ts4_word)(t15) + 0) = (ts4_word)(ts4_word)lbl_880F3018;
                                    p17 = (ts4_word)t15;
                                } else {
                                    p17 = (ts4_word)0;
                                }
                                t18 = *(volatile ts4_word *)((char *)(ts4_word)(p17) + 0);
                                (void)sp2.w[2];
                                t21 = ((ts4_word (*)(ts4_word, ts4_args3))((*(volatile ts4_word *)((char *)(ts4_word)(t18) + 4))))((ts4_word)p17, sp2);
                                p22 = (ts4_word)t21;
                            }
                            p36 = (ts4_word)p22;
                        }
                        p50 = (ts4_word)p36;
                    }
                    p64 = (ts4_word)p50;
                }
                p78 = (ts4_word)p64;
            }
            p92 = (ts4_word)p78;
        }
        p106 = (ts4_word)p92;
    }
    return p106;
}
