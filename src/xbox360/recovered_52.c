/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88001A68[];
extern char lbl_880C0FEC[];
extern char lbl_880E3E3C[];
ts4_word fn_88421338();
ts4_word fn_885EB698();
void ts4_object_finalize();
void ts4_string_assign_concat_8819B4C8();
ts4_word ts4_tailcall_NetDll_bind_884F02A0();
ts4_word ts4_tailcall_NetDll_socket_884F0240();
ts4_word ts4_tailcall_memcpy_88421450();
ts4_word ts4_vector_erase_range_881B4740();
ts4_word ts4_vector_erase_range_881B47A8();

/* Swing_DLL.xex 0x881E2CC0: get u32@0x0, u32@-0x10, u32@0x0, u32@0x10, vcall, u32@0x0 */
ts4_word fn_881E2CC0(ts4_word a0, int a1, ts4_word a2)
{
    ts4_word h1;
    ts4_word t2;
    ts4_word loc50[4];
    ts4_word t5;
    ts4_word t6;

    h1 = (ts4_word)((char *)(ts4_word)(a2) + 0);
    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)h1)) + -16);
    t5 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)(((*(ts4_word *)((char *)(ts4_word)(t2) + 0)))) + 16))))((ts4_word)t2);
    *(volatile unsigned char *)((char *)loc50 + 0) = (unsigned char)a1;
    t6 = *(volatile ts4_word *)h1;
    *(ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(t5 + 16);
    ts4_string_assign_concat_8819B4C8((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)1, (ts4_word)t6, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t6) + -12)));
    return a0;
}

/* Swing_DLL.xex 0x885EB9F8: if_call_seq u32@0x10, u32@0xc, fn_88421338, fn_885EB698, u8@0x1, u8@0x0 */
void fn_885EB9F8(int a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word p6;
    ts4_word p8;
    ts4_word t2;
    ts4_word t10;

    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    if ((int)((*(ts4_word *)((char *)(ts4_word)(a0) + 16)) & 0x3fffffff) > (int)(70 + t2)) {
        p8 = (ts4_word)0;
        p6 = (ts4_word)0;
        if ((ts4_word)a1 != 0) {
            p8 = (ts4_word)(1 + (fn_88421338((ts4_word)a1)));
            p6 = (ts4_word)((int)(p8) % 2);
        }
        h1 = (ts4_word)(p6 + p8);
        t10 = fn_885EB698((ts4_word)(a0 + 8), (ts4_word)h1);
        *(unsigned char *)((char *)(ts4_word)(t10) + 0) = (unsigned char)80;
        *(unsigned char *)((char *)(ts4_word)(t10) + 1) = (unsigned char)h1;
        *(unsigned short *)((char *)(ts4_word)(t10) + 2) = (unsigned short)0;
        *(unsigned short *)((char *)(ts4_word)(t10) + 4) = (unsigned short)0;
        if ((int)p8 > 0) {
            ts4_tailcall_memcpy_88421450((ts4_word)(t10 + 6), (ts4_word)a1, (ts4_word)p8);
            if ((int)p6 != 0) {
                *(unsigned char *)((char *)(ts4_word)((t10 + p8)) + 6) = (unsigned char)0;
            }
        }
    }
    return;
}

/* Swing_DLL.xex 0x885EDE48: addr lbl_880C0FEC, u32@0x4, u32@0x0, u32@0x8, u32@0xc, u32@0x18 */
void fn_885EDE48(ts4_word a0)
{
    float t1;

    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_880C0FEC;
    t1 = *(float *)lbl_88001A68;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 16) = t1;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(ts4_word *)(24 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
    return;
}

/* Swing_DLL.xex 0x887FC678: call_seq u32@0x4, u32@0x10, lbl_880E3E3C, u32@0x14, u32@0x18, u32@0x1c */
ts4_word fn_887FC678(ts4_word a0)
{
    ts4_word h3;
    ts4_word t306;
    ts4_word h2;
    ts4_word t206;
    ts4_word t106;
    ts4_word h1;
    ts4_word t3;
    ts4_word t6;

    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880E3E3C;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)-1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)-1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 72) = (ts4_word)0;
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 80);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 76) = (ts4_word)0;
    *(volatile ts4_word *)h1 = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)0;
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 92);
    *(volatile ts4_word *)h3 = (ts4_word)0;
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 96);
    *(volatile ts4_word *)h2 = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)0;
    ts4_object_finalize((ts4_word)(a0 + 44));
    ts4_object_finalize((ts4_word)(a0 + 68));
    t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 84);
    t106 = (*(volatile ts4_word *)h1);
    ts4_vector_erase_range_881B4740((ts4_word)(a0 + 80), (ts4_word)t106, (ts4_word)t3);
    t6 = *(volatile ts4_word *)h2;
    t306 = (*(volatile ts4_word *)h3);
    t206 = t306;
    ts4_vector_erase_range_881B47A8((ts4_word)(a0 + 92), (ts4_word)t206, (ts4_word)t6);
    return a0;
}

/* Swing_DLL.xex 0x88932D98: if_get u32@0x0, u32@0x1c, vcall, u32@0x0, u32@0x18, vcall */
ts4_word fn_88932D98(ts4_word a0, int a1, int a2)
{
    ts4_word t3;
    ts4_word t7;
    ts4_word t10;
    int t13;

    if ((int)a2 != -1) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a2;
        return 1;
    }
    t3 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 28))))((ts4_word)a0);
    t7 = ts4_tailcall_NetDll_socket_884F0240((ts4_word)2, (ts4_word)(((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 24))))((ts4_word)a0)), (ts4_word)t3);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)t7;
    if ((int)t7 == -1) {
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 8))))((ts4_word)a0);
        return 0;
    }
    t10 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 0))) + 28))))((ts4_word)a1);
    t13 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 0))) + 20))))((ts4_word)a1);
    if ((int)(ts4_tailcall_NetDll_bind_884F02A0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)t13, (ts4_word)t10)) != 0) {
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 8))))((ts4_word)a0);
        return 0;
    }
    return 1;
}
