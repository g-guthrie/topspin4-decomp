/* Loader_DLL.xex 0x83353478. Pack a four-word descriptor, preserving
   bits 3..7 and 14..15 of the third word. */
typedef unsigned int Word;

void fn_83353478(Word *out, Word address, Word payload, Word flag,
                 Word high, Word middle, Word low)
{
    Word previous = out[2];
    Word offset = (((address >> 20) + 512) & 0x1000) + (address & 0x1ffffffc);
    Word fields = ((flag << 3) & 8) | 0x4b00 | (high & 7);
    out[0] = (offset >> 2) | 0x40000000;
    out[1] = 0x4b000000;
    out[2] = ((((fields << 8) | (middle & 63)) << 8) |
              (previous & 0xc0f8) | (low & 7));
    out[3] = 0x4b000000 | (payload & 0x7fffff);
}
