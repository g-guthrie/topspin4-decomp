/* default.xex 0x82012650. The tag depends on the linked function address. */
unsigned int fn_82012650(unsigned int value)
{
    unsigned int address = (unsigned int)(unsigned long)&fn_82012650;
    return 0x80000000u | ((address << 16) & 0x7fff0000u) | value;
}
