/* Shared instruction families, checked with Xbox MSVC 16.00.10224.00.
   Function suffixes identify the target module's original addresses. */
typedef unsigned long ts4_word;

/* Store the three high bytes of the shifted value in the indexed slot. */
void fn_885BFE20(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word h1;
    ts4_word locm10[1];
    unsigned char t1;

    (void)a2;
    locm10[0] = (ts4_word)(a0 << 4);
    t1 = *(unsigned char *)((char *)locm10 + 2);
    h1 = (ts4_word)(((a3 + (a3 << 1)) + a1));
    *(unsigned short *)((char *)(ts4_word)h1 + 0) = (unsigned short)(*(unsigned short *)((char *)locm10 + 0));
    *(unsigned char *)((char *)(ts4_word)h1 + 2) = (unsigned char)t1;
    return;
}
