/* Resize either array by removing its tail or appending default records.
   Both variants construct two embedded objects and release them in reverse. */
typedef unsigned long Word;

Word ts4_call_seq_u32_off0_88159AC0(Word);
Word fn_88159870(Word);
void ts4_destroy_owned_object(void *);

void fn_88159748(Word, Word, Word);
void fn_8815A4A8(Word, Word, Word, void *);

Word fn_88158FF8(Word array, Word count)
{
    struct { Word prefix, first[3], second[6]; } item;
    Word begin, end;

    ts4_call_seq_u32_off0_88159AC0((Word)item.first);
    ts4_call_seq_u32_off0_88159AC0((Word)item.second);
    end = *(volatile Word *)(array + 4);
    item.second[3] = 0;
    item.second[4] = 0;
    item.second[5] = 0;
    begin = *(volatile Word *)array;
    if (count < (Word)((int)(end - begin) / 40)) {
        fn_88159748(array, begin + count * 40, end);
    } else {
        end = *(volatile Word *)(array + 4);
        fn_8815A4A8(array, end, count - (int)(end - begin) / 40, &item);
        if (item.second[3])
            ts4_destroy_owned_object((void *)item.second[3]);
    }
    fn_88159870((Word)item.second);
    return fn_88159870((Word)item.first);
}

void fn_881597D8(Word, Word, Word);
void fn_8815A698(Word, Word, Word, void *);

Word fn_881590C0(Word array, Word count)
{
    struct { Word prefix, first[3], second[10]; } item;
    Word begin, end;

    ts4_call_seq_u32_off0_88159AC0((Word)item.first);
    ts4_call_seq_u32_off0_88159AC0((Word)item.second);
    end = *(volatile Word *)(array + 4);
    item.second[4] = 0;
    item.second[5] = 0;
    item.second[6] = 0;
    begin = *(volatile Word *)array;
    if (count < (Word)((int)(end - begin) / 44)) {
        fn_881597D8(array, begin + count * 44, end);
    } else {
        end = *(volatile Word *)(array + 4);
        fn_8815A698(array, end, count - (int)(end - begin) / 44, &item);
        if (item.second[4])
            ts4_destroy_owned_object((void *)item.second[4]);
    }
    fn_88159870((Word)item.second);
    return fn_88159870((Word)item.first);
}
