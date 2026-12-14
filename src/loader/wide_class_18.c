extern unsigned short *lbl_8352CD50;

int fn_833F51C0(unsigned short c, unsigned short mask)
{
    if (c != 0xffff && c < 0x100) return lbl_8352CD50[c] & mask;
    return 0;
}
