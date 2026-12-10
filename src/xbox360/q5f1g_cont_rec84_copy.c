/* Swing_DLL.xex 0x8816B028: std::copy (STLport counted forward loop) over 0x84-byte records made of nine
 * 12-byte strings, one u32 vector, a flag byte and two words (cont). Returns the advanced destination.
 * Sisters: cw2_core_b.c copy helpers (0x28/0x30-byte elements). */
typedef unsigned int u32;
typedef unsigned char u8;

void ts4_string_assign_string_88150600(void *dst, void *src);
void ts4_u32vec_assign_881BD170(void *dst, void *src);

struct Q5f1gRec84 {
    char s00[0xc];
    char s0c[0xc];
    char s18[0xc];
    char v24[0xc];
    u8 b30;
    u8 pad31[3];
    char s34[0xc];
    char s40[0xc];
    char s4c[0xc];
    char s58[0xc];
    u32 w64;
    u32 w68;
    char s6c[0xc];
    char s78[0xc];
};

struct Q5f1gRec84 *ts4_rec84_copy_8816B028(struct Q5f1gRec84 *first, struct Q5f1gRec84 *last, struct Q5f1gRec84 *dst)
{
    int n = last - first;
    for (; n > 0; --n) {
        ts4_string_assign_string_88150600(dst->s00, first->s00);
        ts4_string_assign_string_88150600(dst->s0c, first->s0c);
        ts4_string_assign_string_88150600(dst->s18, first->s18);
        ts4_u32vec_assign_881BD170(dst->v24, first->v24);
        dst->b30 = first->b30;
        ts4_string_assign_string_88150600(dst->s34, first->s34);
        ts4_string_assign_string_88150600(dst->s40, first->s40);
        ts4_string_assign_string_88150600(dst->s4c, first->s4c);
        ts4_string_assign_string_88150600(dst->s58, first->s58);
        dst->w64 = first->w64;
        dst->w68 = first->w68;
        ts4_string_assign_string_88150600(dst->s6c, first->s6c);
        ts4_string_assign_string_88150600(dst->s78, first->s78);
        ++first;
        ++dst;
    }
    return dst;
}
