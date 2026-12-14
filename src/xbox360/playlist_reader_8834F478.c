/* Swing_DLL.xex 0x8834F478. Parse a PLS stream and publish file, title
   and length entries. Ignore the entry count and version values. */
typedef unsigned long Word;

extern char lbl_88028D30[], lbl_8802AF20[], lbl_8802AF28[];
extern char lbl_8802B008[], lbl_8802B010[], lbl_8802B018[];
extern char lbl_8802B028[], lbl_8802B030[], lbl_880E1540[];
int fn_88319C40(Word, Word, Word);
int fn_8834EA20(Word, char *, Word, Word *);
int fn_883298D8(const char *, const char *, Word);
Word ts4_tailcall_fn_88564B00_88564770(Word);
Word ts4_if_call_seq_u32_off104_883777F0(Word, Word, Word, Word, Word, Word, Word);

Word fn_8834F478(Word reader)
{
    struct {
        Word size;
        Word length[3];
        char text[520];
    } field;
    int status = fn_88319C40(*(Word *)(reader + 264), 0, 0);
    if (status != 0)
        return status;
    if (fn_8834EA20(reader, field.text, 512, 0) != 0)
        return 25;
    if (fn_883298D8(field.text, lbl_8802B030, 10) != 0)
        return 25;

    while (fn_8834EA20(reader, field.text, 512, 0) == 0) {
        if (fn_883298D8(lbl_8802B008, field.text, 4) == 0) {
            if (fn_8834EA20(reader, field.text, 512, &field.size) != 0)
                break;
            ts4_if_call_seq_u32_off104_883777F0(reader, 8, (Word)lbl_8802AF28,
                                                (Word)field.text, field.size + 1, 3, 0);
        } else if (fn_883298D8(lbl_880E1540, field.text, 5) == 0) {
            if (fn_8834EA20(reader, field.text, 512, &field.size) != 0)
                break;
            ts4_if_call_seq_u32_off104_883777F0(reader, 8, (Word)lbl_88028D30,
                                                (Word)field.text, field.size + 1, 3, 0);
        } else if (fn_883298D8(lbl_8802B010, field.text, 6) == 0) {
            field.length[0] = 0;
            if (fn_8834EA20(reader, field.text, 512, &field.size) != 0)
                break;
            field.text[field.size] = 0;
            field.length[0] = ts4_tailcall_fn_88564B00_88564770((Word)field.text);
            ts4_if_call_seq_u32_off104_883777F0(reader, 8, (Word)lbl_8802AF20,
                                                (Word)field.length, 4, 1, 0);
        } else if (fn_883298D8(lbl_8802B018, field.text, 15) != 0) {
            if (fn_883298D8(lbl_8802B028, field.text, 7) == 0) {
                if (fn_8834EA20(reader, field.text, 512, 0) != 0)
                    break;
            }
        } else if (fn_8834EA20(reader, field.text, 512, 0) != 0) {
            break;
        }
    }
    return 0;
}
