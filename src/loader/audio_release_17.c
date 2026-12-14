/* Release the owner allocation and then the nested allocations for
   each 0x6f0-byte entry. Reload the slot after calls that can change it. */
typedef unsigned long ts4_word;

ts4_word ts4_tailcall_fn_8340D830_831BB278(ts4_word);

ts4_word fn_8318BC90(ts4_word owner, ts4_word entries)
{
    ts4_word result = *(ts4_word *)(owner + 8);
    ts4_word header = *(ts4_word *)owner;
    int index;

    if (result) {
        result = ts4_tailcall_fn_8340D830_831BB278(result);
        *(ts4_word *)(owner + 8) = 0;
    }
    if (header && entries && *(unsigned short *)(header + 34)) {
        index = 0;
        do {
            ts4_word entry = entries + index * 1776;
            if (entry) {
                ts4_word *slot = (ts4_word *)(entry + 424);
                ts4_word item = *slot;
                if (item && *(ts4_word *)(item + 4)) {
                    ts4_tailcall_fn_8340D830_831BB278(*(ts4_word *)(item + 4));
                    *(ts4_word *)(*slot + 4) = 0;
                }
                result = *slot;
                if (result) {
                    result = ts4_tailcall_fn_8340D830_831BB278(result);
                    *slot = 0;
                }
            }
            index = (short)(index + 1);
        } while (index < *(unsigned short *)(header + 34));
    }
    return result;
}

ts4_word ts4_tailcall_fn_8340D830_832522A8(ts4_word);

ts4_word fn_8323A748(ts4_word owner, ts4_word entries)
{
    ts4_word result = *(ts4_word *)(owner + 8);
    ts4_word header = *(ts4_word *)owner;
    int index;

    if (result) {
        result = ts4_tailcall_fn_8340D830_832522A8(result);
        *(ts4_word *)(owner + 8) = 0;
    }
    if (header && entries && *(unsigned short *)(header + 34)) {
        index = 0;
        do {
            ts4_word entry = entries + index * 1776;
            if (entry) {
                ts4_word *slot = (ts4_word *)(entry + 424);
                ts4_word item = *slot;
                if (item && *(ts4_word *)(item + 4)) {
                    ts4_tailcall_fn_8340D830_832522A8(*(ts4_word *)(item + 4));
                    *(ts4_word *)(*slot + 4) = 0;
                }
                result = *slot;
                if (result) {
                    result = ts4_tailcall_fn_8340D830_832522A8(result);
                    *slot = 0;
                }
            }
            index = (short)(index + 1);
        } while (index < *(unsigned short *)(header + 34));
    }
    return result;
}
