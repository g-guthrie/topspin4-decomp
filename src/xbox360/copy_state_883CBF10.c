/* Swing_DLL.xex 0x883CBF10, MSVC 16.00.10224.00 /O2 /Oi /O1. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
#else
typedef unsigned long long ts4_u64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88001A68[];
ts4_word fn_8857ACB8();

typedef struct ListHead {
    struct ListHead *next;
    struct ListHead *prev;
    unsigned count;
} ListHead;

ts4_word fn_883CBF10(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    float t3;
    float t4;
    float t11;
    unsigned short t18;
    unsigned flag;
    ListHead *head;
    ts4_word t21;
    ts4_word t29;
    ts4_word t44;
    ts4_word t47;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 172);
    *(ts4_word *)((char *)(ts4_word)(a1) + 40) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(t2) + 16) = (ts4_word)0;
    t3 = *(float *)((char *)(ts4_word)(a0) + 48);
    t4 = *(float *)lbl_88001A68;
    *(float *)((char *)(ts4_word)(a1) + 48) = t3;
    *(float *)((char *)(ts4_word)(a1) + 52) = t4;
    *(float *)((char *)(ts4_word)(a1) + 56) = (*(float *)((char *)(ts4_word)(a0) + 56));
    *(ts4_word *)((char *)(ts4_word)(a1) + 60) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 60));
    fn_8857ACB8((ts4_word)(a1 + 176), (ts4_word)(a0 + 176), (ts4_word)12);
    fn_8857ACB8((ts4_word)(a1 + 188), (ts4_word)(a0 + 188), (ts4_word)12);
    *(ts4_word *)((char *)(ts4_word)(a1) + 64) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 64));
    *(float *)((char *)(ts4_word)(a1) + 212) = (*(float *)((char *)(ts4_word)(a0) + 212));
    t11 = *(float *)((char *)(ts4_word)(a0) + 216);
    *(ts4_word *)((char *)(ts4_word)(a1) + 68) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a1) + 216) = t11;
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 72) = (ts4_u64)0;
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 80) = (ts4_u64)0;
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 88) = (ts4_u64)0;
    fn_8857ACB8((ts4_word)(a1 + 280), (ts4_word)(a0 + 280), (ts4_word)32);
    *(ts4_word *)((char *)(ts4_word)(a1) + 96) = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 96)) & 0xffff8fff) & 0xfffeffff);
    *(unsigned short *)((char *)(ts4_word)(a1) + 100) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 100));
    *(ts4_word *)((char *)(ts4_word)(a1) + 112) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 112));
    *(ts4_word *)((char *)(ts4_word)(a1) + 116) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 116));
    *(ts4_word *)((char *)(ts4_word)(a1) + 120) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 120));
    t18 = *(unsigned short *)((char *)(ts4_word)(a0) + 100);
    flag = (t18 >> 5) & 1;
    if (!flag) {
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 172))) + 24) = (ts4_word)flag;
    }
    t21 = *(ts4_word *)((char *)(ts4_word)(a1) + 172);
    head = (ListHead *)(t21 + 4);
    ((volatile ListHead *)head)->next = head;
    ((volatile ListHead *)head)->prev = head;
    ((volatile ListHead *)head)->count = 0;
    *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 172))) + 0) = (ts4_word)a0;
    *(float *)((char *)(ts4_word)(a1) + 128) = (*(float *)((char *)(ts4_word)(a0) + 128));
    *(float *)((char *)(ts4_word)(a1) + 132) = (*(float *)((char *)(ts4_word)(a0) + 132));
    *(ts4_word *)((char *)(ts4_word)(a1) + 136) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 136));
    *(ts4_word *)((char *)(ts4_word)(a1) + 244) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 244));
    fn_8857ACB8((ts4_word)(a1 + 220), (ts4_word)(a0 + 220), (ts4_word)12);
    *(float *)((char *)(ts4_word)(a1) + 248) = (*(float *)((char *)(ts4_word)(a0) + 248));
    t29 = *(ts4_word *)((char *)(ts4_word)(a1) + 172);
    *(float *)((char *)(ts4_word)(a1) + 252) = (*(float *)((char *)(ts4_word)(a0) + 252));
    *(float *)((char *)(ts4_word)(a1) + 256) = (*(float *)((char *)(ts4_word)(a0) + 256));
    *(float *)((char *)(ts4_word)(a1) + 260) = (*(float *)((char *)(ts4_word)(a0) + 260));
    *(float *)((char *)(ts4_word)(a1) + 140) = (*(float *)((char *)(ts4_word)(a0) + 140));
    *(float *)((char *)(ts4_word)(a1) + 144) = (*(float *)((char *)(ts4_word)(a0) + 144));
    *(float *)((char *)(ts4_word)(a1) + 264) = (*(float *)((char *)(ts4_word)(a0) + 264));
    *(float *)((char *)(ts4_word)(a1) + 268) = (*(float *)((char *)(ts4_word)(a0) + 268));
    *(float *)((char *)(ts4_word)(a1) + 272) = (*(float *)((char *)(ts4_word)(a0) + 272));
    *(float *)((char *)(ts4_word)(a1) + 276) = (*(float *)((char *)(ts4_word)(a0) + 276));
    *(unsigned short *)((char *)(ts4_word)(a1) + 164) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 164));
    *(unsigned short *)((char *)(ts4_word)(a1) + 166) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 166));
    *(float *)((char *)(ts4_word)(a1) + 152) = (*(float *)((char *)(ts4_word)(a0) + 152));
    *(float *)((char *)(ts4_word)(a1) + 156) = (*(float *)((char *)(ts4_word)(a0) + 156));
    *(float *)((char *)(ts4_word)(a1) + 160) = (*(float *)((char *)(ts4_word)(a0) + 160));
    *(unsigned short *)((char *)(ts4_word)(t29) + 28) = (unsigned short)0;
    t44 = *(ts4_word *)((char *)(ts4_word)(a0) + 312);
    t47 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t44) + 0))) + 124))))((ts4_word)t44, (ts4_word)a1);
    return t47;
}
