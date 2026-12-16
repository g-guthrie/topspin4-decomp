/* Swing_DLL.xex 0x8842A718. Look up the source and two destination
   properties, then write the negated and original values respectively. */
typedef unsigned long Word;
extern char lbl_8803FE64[], lbl_8803FE58[];
extern Word ts4_if_call_seq_u32_off4_88428890(Word, Word, Word);
extern Word ts4_get_u32_off0_88428960(Word, Word);
extern Word ts4_get_u32_off0_884289B8(Word, Word);

Word fn_8842A718(Word src, Word dst)
{
    struct { Word valid[2], input[2], negative[2], positive[2]; } f;
    Word result, value;
    float negated;
    ts4_if_call_seq_u32_off4_88428890((Word)f.negative, dst, (Word)lbl_8803FE64);
    ts4_if_call_seq_u32_off4_88428890((Word)f.positive, dst, (Word)lbl_8803FE58);
    ts4_if_call_seq_u32_off4_88428890((Word)f.input, src, (Word)lbl_8803FE58);
    result = ts4_get_u32_off0_88428960((Word)f.valid, (Word)f.negative);
    if (!*(unsigned char *)result)
        return result;
    result = ts4_get_u32_off0_88428960((Word)f.valid, (Word)f.positive);
    if (!*(unsigned char *)result)
        return result;
    result = ts4_get_u32_off0_88428960((Word)f.valid, (Word)f.input);
    if (!*(unsigned char *)result)
        return result;
    negated = -*(float *)ts4_get_u32_off0_884289B8((Word)f.input, 0);
    *(float *)ts4_get_u32_off0_884289B8((Word)f.negative, 0) = negated;
    value = ts4_get_u32_off0_884289B8((Word)f.input, 0);
    result = ts4_get_u32_off0_884289B8((Word)f.positive, 0);
    *(float *)result = *(float *)value;
    return result;
}
