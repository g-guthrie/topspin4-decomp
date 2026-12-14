/* Swing_DLL.xex. Copy and translate named physics properties between versions. */
typedef unsigned long Word;
extern char lbl_8803FBD4[], lbl_8803FBD0[], lbl_8804070C[], lbl_880406FC[];
extern char lbl_880406EC[], lbl_880406D8[], lbl_880406B8[];
extern float lbl_88028C14, lbl_88001A20;
Word ts4_if_call_seq_u32_off4_88428890(Word, Word, Word);
Word ts4_get_u32_off0_88428960(Word, Word);
Word ts4_get_u32_off0_88428A18(Word, Word);
Word ts4_get_u32_off0_884289A8(Word, Word);
Word ts4_get_u32_off0_884289B8(Word, Word);

#define LOOKUP(slot, obj, key) ts4_if_call_seq_u32_off4_88428890((Word)(slot), obj, (Word)(key))
#define CHECK(slot) ts4_get_u32_off0_88428960((Word)frame.check, (Word)(slot))
#define FLOAT_AT(slot) ts4_get_u32_off0_884289B8((Word)(slot), 0)
#define BYTE_AT(slot) ts4_get_u32_off0_88428A18((Word)(slot), 0)

/* tau to strength */
void fn_8842A678(Word source, Word destination)
{
    struct { Word check[2], from[2], to[4]; } frame;
    LOOKUP(frame.to, destination, lbl_8803FBD4);
    LOOKUP(frame.from, source, lbl_8803FBD0);
    if (*(unsigned char *)CHECK(frame.to) && *(unsigned char *)CHECK(frame.from)) {
        Word from = FLOAT_AT(frame.from);
        Word to = FLOAT_AT(frame.to);
        *(float *)to = *(float *)from;
    }
}

/* characterRadius to contactAngleSensitivity */
void fn_8842B3E0(Word source, Word destination)
{
    struct { Word check[2], from[2], to[4]; } frame;
    LOOKUP(frame.to, destination, lbl_8804070C);
    LOOKUP(frame.from, source, lbl_880406FC);
    if (*(unsigned char *)CHECK(frame.to) && *(unsigned char *)CHECK(frame.from)) {
        Word from = FLOAT_AT(frame.from);
        Word to = FLOAT_AT(frame.to);
        *(float *)to = *(float *)from;
    }
}

/* Remap simulationType, then convert synchronizeFrameAndPhysicsTime
   to the corresponding frameMarkerPsiSnap setting. */
Word fn_8842B238(Word source, Word destination)
{
    struct { Word check[2], newType[2], snap[2], oldType[2], sync[4]; } frame;
    Word result;

    LOOKUP(frame.newType, destination, lbl_880406EC);
    LOOKUP(frame.oldType, source, lbl_880406EC);
    if (*(unsigned char *)CHECK(frame.newType) && *(unsigned char *)CHECK(frame.oldType)) {
        switch ((Word)(*(signed char *)BYTE_AT(frame.oldType) - 1)) {
        case 0: case 1: case 2:
            *(unsigned char *)BYTE_AT(frame.newType) = 1;
            break;
        case 3: case 4: case 5:
            *(unsigned char *)BYTE_AT(frame.newType) = 2;
            break;
        case 6: case 7:
            *(unsigned char *)BYTE_AT(frame.newType) = 0;
            break;
        case 8:
            *(unsigned char *)BYTE_AT(frame.newType) = 3;
            break;
        }
    }
    LOOKUP(frame.snap, destination, lbl_880406D8);
    LOOKUP(frame.sync, source, lbl_880406B8);
    result = CHECK(frame.sync);
    if (*(unsigned char *)result) {
        result = CHECK(frame.snap);
        if (*(unsigned char *)result) {
            if (*(unsigned char *)ts4_get_u32_off0_884289A8((Word)frame.sync, 0) == 1) {
                result = FLOAT_AT(frame.snap);
                *(float *)result = lbl_88028C14;
                return result;
            }
            result = FLOAT_AT(frame.snap);
            *(float *)result = lbl_88001A20;
        }
    }
    return result;
}
