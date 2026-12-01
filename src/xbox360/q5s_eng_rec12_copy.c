/* q5s_eng_rec12_copy.c -- STLport copy() / copy_backward() over 12-byte {word, float, 4 bytes} records */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngRec12 {
    u32 id;          /* +0x0 */
    float value;     /* +0x4 */
    u8 b[4];         /* +0x8 */
} EngRec12;

/* 0x882683B8: random-access copy, returns the end of the destination range */
EngRec12 *ts4_rec12_copy_882683B8(const EngRec12 *first, const EngRec12 *last, EngRec12 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        result->id = first->id;
        result->value = first->value;
        result->b[0] = first->b[0];
        result->b[1] = first->b[1];
        result->b[2] = first->b[2];
        result->b[3] = first->b[3];
        ++first;
        ++result;
    }
    return result;
}

/* 0x88268EE0: random-access copy_backward, returns the start of the destination range */
EngRec12 *ts4_rec12_copy_backward_88268EE0(const EngRec12 *first, const EngRec12 *last, EngRec12 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --last;
        --result;
        result->id = last->id;
        result->value = last->value;
        result->b[0] = last->b[0];
        result->b[1] = last->b[1];
        result->b[2] = last->b[2];
        result->b[3] = last->b[3];
    }
    return result;
}
