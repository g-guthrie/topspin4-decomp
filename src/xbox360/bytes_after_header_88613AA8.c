/*
 * Swing 0x88613AA8: count bytes between the end of a variable-length
 * header and an end pointer. Bit 1 in the third word adds eight bytes.
 * The address-taken length keeps MSVC's addi in the same register.
 */
typedef struct Ts4Header88613AA8 {
    unsigned int words[2];
    unsigned int flags;
} Ts4Header88613AA8;

int ts4_bytes_after_header_88613AA8(const Ts4Header88613AA8 *header, const unsigned char *end)
{
    unsigned char extended = (header->flags >> 1) & 1;
    int length = extended ? 20 : 12;
    const int *size = &length;
    return (int)((end - *size) - (const unsigned char *)header);
}
