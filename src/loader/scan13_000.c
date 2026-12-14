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

extern char fn_8324DB60[];
extern char fn_8324EAB8[];
extern char fn_8324EC50[];
extern char fn_8324ED00[];
extern char fn_8324EE30[];
extern char fn_8324F080[];
extern char fn_8324F350[];
extern char fn_8324F3C0[];
extern char fn_83251AF8[];
extern char fn_83251BA0[];
extern char fn_83251DE8[];
extern char fn_83251F28[];
extern char lbl_8352A1D4[];
extern char lbl_8352A1DC[];
extern char lbl_8352A1E0[];
extern char ts4_if_get_u32_off20_83251D08[];
extern char ts4_if_set_u32_off0_83250F30[];
extern char ts4_tailcall_fn_8324E680_8324EAB0[];
extern char ts4_tailcall_fn_83251860_83251AF0[];
extern char ts4_tailcall_fn_83251D20_83251DE0[];
extern char ts4l_if_call_seq_fn_83233D10_83250DF8[];
extern char ts4l_if_call_seq_u32_off2c_8324E980[];
extern char ts4l_if_call_seq_u32_off2c_8324EA08[];
extern char ts4l_if_call_seq_u32_off2c_832519E8[];
extern char ts4l_if_call_seq_u32_off2c_83251A68[];
ts4_word fn_83233BA8();
ts4_word fn_83233E08();

/* Loader_DLL.xex 0x8324F570: if_call_seq u32@lbl_8352A1D4, fn_83233E08, u32@lbl_8352A1E0, fn_83233BA8, fn_8324DB60, ts4l_if_call_seq_u32_off2c_8324E980 */
ts4_word ts4l_if_call_seq_u32_lbl_8352A1D4_8324F570(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word loc50[4];
    int t2;
    ts4_word t4;
    int t6;
    int t8;

    (void)a1;
    t2 = fn_83233E08((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352A1D4), (ts4_word)(ts4_word)&loc50[0]);
    p10 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t4 = loc50[0];
        if ((ts4_word)t4 != 0) {
            t6 = fn_83233BA8((ts4_word)t4, (ts4_word)(*(ts4_word *)lbl_8352A1E0));
            if ((int)t6 != 0) {
                return ((2152726528) | 3);
            }
        }
        *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)(ts4_word)fn_8324DB60;
        *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)(ts4_word)ts4l_if_call_seq_u32_off2c_8324E980;
        *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)(ts4_word)ts4_tailcall_fn_8324E680_8324EAB0;
        *(ts4_word *)((char *)(ts4_word)(a3) + 12) = (ts4_word)(ts4_word)fn_8324F350;
        *(ts4_word *)((char *)(ts4_word)(a3) + 44) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a3) + 16) = (ts4_word)(ts4_word)fn_8324F3C0;
        *(ts4_word *)((char *)(ts4_word)(a3) + 20) = (ts4_word)(ts4_word)fn_8324EAB8;
        *(ts4_word *)((char *)(ts4_word)(a3) + 24) = (ts4_word)(ts4_word)fn_8324EC50;
        *(ts4_word *)((char *)(ts4_word)(a3) + 28) = (ts4_word)(ts4_word)fn_8324ED00;
        *(ts4_word *)((char *)(ts4_word)(a3) + 32) = (ts4_word)(ts4_word)fn_8324EE30;
        *(ts4_word *)((char *)(ts4_word)(a3) + 36) = (ts4_word)(ts4_word)fn_8324F080;
        *(ts4_word *)((char *)(ts4_word)(a3) + 40) = (ts4_word)(ts4_word)ts4l_if_call_seq_u32_off2c_8324EA08;
        t8 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
        p9 = (ts4_word)0;
        if ((int)t8 == 0) {
            p9 = (ts4_word)(5242880);
        }
        p10 = (ts4_word)p9;
    }
    return p10;
}

/* Loader_DLL.xex 0x83252048: if_call_seq u32@lbl_8352A1D4, fn_83233E08, u32@lbl_8352A1DC, fn_83233BA8, u32@0x2c, ts4l_if_call_seq_fn_83233D10_83250DF8 */
ts4_word ts4l_if_call_seq_u32_lbl_8352A1D4_83252048(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p8;
    ts4_word p9;
    ts4_word p10;
    ts4_word loc50[4];
    int t2;
    ts4_word t4;
    int t6;
    int t7;

    (void)a1;
    t2 = fn_83233E08((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352A1D4), (ts4_word)(ts4_word)&loc50[0]);
    p10 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t4 = loc50[0];
        if ((ts4_word)t4 != 0) {
            t6 = fn_83233BA8((ts4_word)t4, (ts4_word)(*(ts4_word *)lbl_8352A1DC));
            if ((int)t6 == 0) {
                *(ts4_word *)((char *)(ts4_word)(a3) + 44) = (ts4_word)t6;
                *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)(ts4_word)ts4l_if_call_seq_fn_83233D10_83250DF8;
                *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)(ts4_word)ts4l_if_call_seq_u32_off2c_832519E8;
                *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)(ts4_word)ts4_tailcall_fn_83251860_83251AF0;
                *(ts4_word *)((char *)(ts4_word)(a3) + 12) = (ts4_word)(ts4_word)ts4_tailcall_fn_83251D20_83251DE0;
                *(ts4_word *)((char *)(ts4_word)(a3) + 16) = (ts4_word)(ts4_word)fn_83251DE8;
                *(ts4_word *)((char *)(ts4_word)(a3) + 20) = (ts4_word)(ts4_word)fn_83251F28;
                *(ts4_word *)((char *)(ts4_word)(a3) + 24) = (ts4_word)(ts4_word)fn_83251AF8;
                *(ts4_word *)((char *)(ts4_word)(a3) + 28) = (ts4_word)(ts4_word)fn_83251BA0;
                *(ts4_word *)((char *)(ts4_word)(a3) + 32) = (ts4_word)(ts4_word)ts4_if_set_u32_off0_83250F30;
                *(ts4_word *)((char *)(ts4_word)(a3) + 36) = (ts4_word)(ts4_word)ts4_if_get_u32_off20_83251D08;
                *(ts4_word *)((char *)(ts4_word)(a3) + 40) = (ts4_word)(ts4_word)ts4l_if_call_seq_u32_off2c_83251A68;
                t7 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
                if ((int)t7 == 1) {
                    return (5242880);
                }
                p8 = (ts4_word)t6;
            } else {
                p8 = (ts4_word)((2152726528) | 3);
            }
            p9 = (ts4_word)p8;
        } else {
            p9 = (ts4_word)((2152726528) | 3);
        }
        p10 = (ts4_word)p9;
    }
    return p10;
}
