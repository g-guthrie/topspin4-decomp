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

extern char lbl_830751E0[];
extern char lbl_830752E0[];
extern char lbl_830753E0[];
extern char lbl_830753F8[];
extern char lbl_8307549C[];
extern char lbl_830754B0[];
extern char lbl_830754BC[];
extern char lbl_830754D0[];
extern char lbl_83075574[];
extern char lbl_83075588[];
ts4_word fn_83444C60();
ts4_word ts4l_jpeg_add_huff_table_83444340();
ts4_word ts4l_jpeg_add_quant_table_83443FF8();

/* Loader_DLL.xex 0x83445028: loop_get u32@0x14, u32@0x0, u32@0x14, u32@0x0, u32@0x14, u32@0x18 */
ts4_word ts4l_loop_get_u32_off14_83445028(ts4_word a0)
{
    ts4_word c20;
    ts4_word lv21;
    ts4_word p22;
    int t1;
    ts4_word t3;
    ts4_word t9;
    ts4_word t12;
    int t23;
    ts4_word t24;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    if ((int)t1 != 100) {
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 20) = (ts4_word)20;
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        *(ts4_word *)((char *)(ts4_word)(t3) + 24) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20));
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 0))))((ts4_word)a0);
    }
    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
    if ((ts4_word)t9 == 0) {
        t12 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 4))) + 0))))((ts4_word)a0, (ts4_word)0, (ts4_word)840);
        *(ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)t12;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)8;
    ts4l_jpeg_add_quant_table_83443FF8((ts4_word)a0, (ts4_word)0, (ts4_word)(ts4_word)lbl_830752E0, (ts4_word)50, (ts4_word)1);
    ts4l_jpeg_add_quant_table_83443FF8((ts4_word)a0, (ts4_word)1, (ts4_word)(ts4_word)lbl_830751E0, (ts4_word)50, (ts4_word)1);
    ts4l_jpeg_add_huff_table_83444340((ts4_word)a0, (ts4_word)(a0 + 88), (ts4_word)(ts4_word)lbl_83075574, (ts4_word)(ts4_word)lbl_83075588);
    ts4l_jpeg_add_huff_table_83444340((ts4_word)a0, (ts4_word)(a0 + 104), (ts4_word)(ts4_word)lbl_830754BC, (ts4_word)(ts4_word)lbl_830754D0);
    ts4l_jpeg_add_huff_table_83444340((ts4_word)a0, (ts4_word)(a0 + 92), (ts4_word)(ts4_word)lbl_8307549C, (ts4_word)(ts4_word)lbl_830754B0);
    ts4l_jpeg_add_huff_table_83444340((ts4_word)a0, (ts4_word)(a0 + 108), (ts4_word)(ts4_word)lbl_830753E0, (ts4_word)(ts4_word)lbl_830753F8);
    c20 = (ts4_word)16;
    lv21 = (ts4_word)0;
    do {
        *(unsigned char *)((char *)(ts4_word)((a0 + 120)) + lv21) = (unsigned char)0;
        *(unsigned char *)((char *)(ts4_word)((a0 + 136)) + lv21) = (unsigned char)1;
        *(unsigned char *)((char *)(ts4_word)((a0 + 152)) + lv21) = (unsigned char)5;
        p22 = (ts4_word)(lv21 + 1);
        lv21 = p22;
    } while (--c20 != 0);
    t23 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
    *(ts4_word *)((char *)(ts4_word)(a0) + 172) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 168) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 176) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 180) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 184) = (ts4_word)0;
    if ((int)t23 > 8) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 184) = (ts4_word)1;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 188) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 192) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 196) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 200) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 204) = (ts4_word)0;
    *(unsigned char *)((char *)(ts4_word)(a0) + 212) = (unsigned char)1;
    *(unsigned char *)((char *)(ts4_word)(a0) + 213) = (unsigned char)1;
    *(unsigned char *)((char *)(ts4_word)(a0) + 214) = (unsigned char)0;
    *(unsigned short *)((char *)(ts4_word)(a0) + 216) = (unsigned short)1;
    *(unsigned short *)((char *)(ts4_word)(a0) + 218) = (unsigned short)1;
    t24 = fn_83444C60((ts4_word)a0);
    return t24;
}
