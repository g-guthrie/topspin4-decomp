typedef unsigned long ts4_word;

ts4_word fn_885996B8(ts4_word a0)
{
    ts4_word t211;
    ts4_word t111;
    int t4;
    ts4_word t6;
    ts4_word t11;

    ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 120))))((ts4_word)a0, (ts4_word)0);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)t4 != 2) {
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 52))) + 40) += t6;
    }
    t211 = (*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    t111 = (*(ts4_word *)((char *)(ts4_word)(t211) + 92));
    t11 = ((ts4_word (*)(ts4_word, ts4_word))(t111))((ts4_word)(a0 + 4), (ts4_word)0);
    return t11;
}
