/* Loader_DLL.xex 0x83297FA8. Apply an index change using the old
   84-byte entry and then refresh the active callback state. */
typedef unsigned long ts4_word;
typedef ts4_word (*Notify11)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word,
                             ts4_word, ts4_word, ts4_word, ts4_word, ts4_word);
typedef ts4_word (*Notify12)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word,
                             ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word);

ts4_word fn_832936F8(ts4_word);
ts4_word fn_83294D80(ts4_word, ts4_word);
ts4_word fn_83325490(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word);
ts4_word fn_833264C0(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word);
ts4_word ts4l_call_seq_fn_8329FBB0_832934B0(ts4_word);

#define FIELD(offset) (*(ts4_word *)((char *)base + (offset)))
#define ENTRY(index, offset) FIELD(0x3a30 + (index) * 84 + (offset))

ts4_word fn_83297FA8(ts4_word base)
{
    ts4_word previous, requested, mode, result;
    ts4_word oldIndex, newIndex, offsetA, offsetB, indexAfterCall;
    int t4, t13, t28, t78;
    ts4_word t8, t9, t10, t11, t12, t19, t20;
    ts4_word t21, t22, t23, t24, t25, t29, t30, t31;
    ts4_word t32, t33, t34, t38, t39, t40, t41, t42, t43;
    ts4_word t44, t48, t49, t50, t51, t52, t53, t54, t59;
    ts4_word t60, t61, t62, t63, t64, t65, t68, t70, t71;
    ts4_word t72, t73, t75, t77, t80;

    previous = FIELD(0x3a2c);
    requested = FIELD(0x3a28);
    result = base;
    if ((int)requested != (int)previous) {
        t4 = FIELD(0x39f4);
        if ((int)t4 != 0 && (int)previous == 0) {
            result = fn_832936F8(base);
        }
        mode = FIELD(0x120);
        if ((int)mode == 0 || (int)mode == 4) {
            t8 = FIELD(0xec0);
            t9 = FIELD(0xdc);
            t10 = FIELD(0xe0);
            t11 = FIELD(0xec4);
            t12 = FIELD(0xec8);
            FIELD(0xf10) = (t8 + t9);
            FIELD(0xf14) = (t11 + t10);
            FIELD(0xf18) = (t12 + t10);
        }
        t13 = FIELD(0x39f4);
        if (((int)t13 != 0 || (int)mode == 1) || (int)mode == 2) {
            oldIndex = FIELD(0x3a2c);
            newIndex = FIELD(0x3a28);
            offsetA = ENTRY(oldIndex, 0x44);
            offsetB = ENTRY(oldIndex, 0x48);
            if ((int)newIndex > (int)oldIndex) {
                t28 = FIELD(0x98);
                if ((int)t28 == 0) {
                    t29 = FIELD(0x50c8);
                    t30 = ENTRY(oldIndex, 0x34);
                    t31 = ENTRY(oldIndex, 0x18);
                    t32 = FIELD(0x3e30);
                    t33 = ENTRY(oldIndex, 0x0);
                    t34 = ENTRY(oldIndex, 0x8);
                    ((Notify11)(t32))(0, FIELD(0xecc), 0, t34, offsetA, 1, 1, t33, t31, t30, (t29 == 0));
                    indexAfterCall = FIELD(0x3a2c);
                    t38 = FIELD(0x50c8);
                    t39 = FIELD(0xed4);
                    t40 = FIELD(0xed0);
                    t41 = FIELD(0x3e2c);
                    t42 = ENTRY(indexAfterCall, 0x1c);
                    t43 = ENTRY(indexAfterCall, 0x38);
                    t44 = ENTRY(indexAfterCall, 0x4);
                    ((Notify12)(t41))(0, t40, t39, 0, (ENTRY(indexAfterCall, 0xc)), offsetB, 1, 1, t44, t42, t43, (t38 == 0));
                }
                t48 = FIELD(0xe0);
                t49 = FIELD(0xec8);
                t50 = FIELD(0xec4);
                t51 = FIELD(0xdc);
                t52 = FIELD(0xec0);
                t53 = FIELD(0xed4);
                t54 = FIELD(0xed0);
                fn_83325490(base, (FIELD(0xecc) + offsetA), (t54 + offsetB), (t53 + offsetB), (t52 + t51), (t50 + t48), (t49 + t48));
            } else {
                t19 = FIELD(0xe0);
                t20 = FIELD(0xec8);
                t21 = FIELD(0xec4);
                t22 = FIELD(0xdc);
                t23 = FIELD(0xec0);
                t24 = FIELD(0xed4);
                t25 = FIELD(0xed0);
                fn_833264C0(base, (FIELD(0xecc) + offsetA), (t25 + offsetB), (t24 + offsetB), (t23 + t22), (t21 + t19), (t20 + t19));
            }
            fn_83294D80(base, 0);
            t59 = FIELD(0x50c8);
            t60 = FIELD(0xa4);
            t61 = FIELD(0xdc);
            t62 = FIELD(0xac);
            t63 = FIELD(0xecc);
            t64 = FIELD(0xcc);
            t65 = FIELD(0xb8);
            ((Notify11)(FIELD(0x3e30)))(0, t63, 0, t62, t61, 1, 1, t60, t65, t64, (t59 == 0));
            t68 = FIELD(0x50c8);
            t70 = FIELD(0xb0);
            t71 = FIELD(0xed4);
            t72 = FIELD(0xed0);
            t73 = FIELD(0xd0);
            t75 = FIELD(0xa8);
            t77 = ((Notify12)(FIELD(0x3e2c)))(0, t72, t71, 0, t70, FIELD(0xe0), 1, 1, t75, FIELD(0xc4), t73, (t68 == 0));
            t78 = FIELD(0x3d0c);
            result = t77;
            if ((int)t78 == 0 && (int)FIELD(0x3a2c) == 0) {
                t80 = ts4l_call_seq_fn_8329FBB0_832934B0(base);
                FIELD(0x3d0c) = 1;
                result = t80;
            }
        }
    }
    FIELD(0x3a2c) = FIELD(0x3a28);
    return result;
}
