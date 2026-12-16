/* Loader_DLL.xex 0x83275540. Keep the repeated slot accesses in order. */
typedef unsigned long Word;
extern Word ts4_tailcall_fn_8340D830_832863B0(Word value);
Word fn_83275540(Word owner)
{
    Word slotResult;
    Word releaseResult;
    Word result;
    Word initial;
    Word value;
    Word status;

    initial = *(volatile Word *)((char *)(Word)(owner) + 16);
    result = (Word)owner;
    if ((Word)initial != 0) {
        releaseResult = (Word)owner;
        if ((Word)(owner + 16) != 0) {
            value = *(volatile Word *)((char *)(Word)((owner + 16)) + 0);
            slotResult = (Word)value;
            if ((Word)value != 0) {
                status = ts4_tailcall_fn_8340D830_832863B0((Word)value);
                *(volatile Word *)((char *)(Word)((owner + 16)) + 0) = (Word)0;
                slotResult = (Word)status;
            }
            releaseResult = (Word)slotResult;
        }
        *(volatile Word *)((char *)(Word)((owner + 16)) + 0) = (Word)0;
        result = (Word)releaseResult;
    }
    return result;
}
