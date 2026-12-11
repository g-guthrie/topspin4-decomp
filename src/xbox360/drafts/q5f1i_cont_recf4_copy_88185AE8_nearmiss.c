/* nearmiss: 17 off (perm best 17); pure scheduling in the block before the fourth string assign: target places
 * 'addi r4,r31,0x28' right after the first lbz and 'addi r3,r30,0x28' after the first vec3's stores; mine places both
 * after the fourth float load. Everything else (cursors at +0xa4, r29 for the leading 12-byte struct) matches.
 * Insensitive to: named arg locals, nested sub-struct helpers at 14 split points, byte types, C++, word3 at 0xb4. */
/* Swing_DLL.xex 0x88185AE8: std::copy (STLport counted forward loop) over 0xF4-byte records: 29 words, three
 * 12-byte strings, flag bytes, floats and a fourth string, copied member by member (cont). Returns the advanced
 * destination. Sister: q5f1g_cont_rec84_copy.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1iText { char *first; char *last; char *capacity; } Q5f1iText;
Q5f1iText *ts4_string_assign_string_88150600(Q5f1iText *self, const Q5f1iText *other);

#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1iVec3 { float x, y, z; } Q5f1iVec3;
static __forceinline void q5f1i_vec3_assign(Q5f1iVec3 *d, const Q5f1iVec3 *s)
{
    d->x = s->x; d->y = s->y; d->z = s->z;
}
typedef struct Q5f1iWord3 { u32 a, b, c; } Q5f1iWord3;
static __forceinline void q5f1i_word3_assign(Q5f1iWord3 *d, const Q5f1iWord3 *s)
{
    d->a = s->a; d->b = s->b; d->c = s->c;
}

struct Q5f1iRecF4 {
    Q5f1iWord3 h00;
    u32 w0c;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
    u32 w20;
    u32 w24;
    u32 w28;
    u32 w2c;
    u32 w30;
    u32 w34;
    u32 w38;
    u32 w3c;
    u32 w40;
    u32 w44;
    u32 w48;
    u32 w4c;
    u32 w50;
    u32 w54;
    u32 w58;
    u32 w5c;
    u32 w60;
    u32 w64;
    u32 w68;
    u32 w6c;
    u32 w70;
    Q5f1iText s74;
    Q5f1iText s80;
    Q5f1iText s8c;
    u8 b98;
    u8 b99;
    u8 b9a;
    u8 b9b;
    Q5f1iVec3 v9c;
    Q5f1iVec3 va8;
    u32 wb4;
    u32 wb8;
    u32 wbc;
    u8 bc0;
    u32 wc4;
    u8 bc8;
    Q5f1iText scc;
    u32 wd8;
    u32 wdc;
    u8 be0;
    u8 be1;
    float fe4;
    float fe8;
    u32 wec;
    u8 bf0;
};

struct Q5f1iRecF4 *ts4_recf4_copy_88185AE8(struct Q5f1iRecF4 *first, struct Q5f1iRecF4 *last, struct Q5f1iRecF4 *dst)
{
    int n = last - first;
    for (; n > 0; --n) {
        dst->h00 = first->h00;
        dst->w0c = first->w0c;
        dst->w10 = first->w10;
        dst->w14 = first->w14;
        dst->w18 = first->w18;
        dst->w1c = first->w1c;
        dst->w20 = first->w20;
        dst->w24 = first->w24;
        dst->w28 = first->w28;
        dst->w2c = first->w2c;
        dst->w30 = first->w30;
        dst->w34 = first->w34;
        dst->w38 = first->w38;
        dst->w3c = first->w3c;
        dst->w40 = first->w40;
        dst->w44 = first->w44;
        dst->w48 = first->w48;
        dst->w4c = first->w4c;
        dst->w50 = first->w50;
        dst->w54 = first->w54;
        dst->w58 = first->w58;
        dst->w5c = first->w5c;
        dst->w60 = first->w60;
        dst->w64 = first->w64;
        dst->w68 = first->w68;
        dst->w6c = first->w6c;
        dst->w70 = first->w70;
        ts4_string_assign_string_88150600(&dst->s74, &first->s74);
        ts4_string_assign_string_88150600(&dst->s80, &first->s80);
        ts4_string_assign_string_88150600(&dst->s8c, &first->s8c);
        dst->b98 = first->b98;
        dst->b99 = first->b99;
        dst->b9a = first->b9a;
        dst->b9b = first->b9b;
        q5f1i_vec3_assign(&dst->v9c, &first->v9c);
        q5f1i_vec3_assign(&dst->va8, &first->va8);
        dst->wb4 = first->wb4;
        dst->wb8 = first->wb8;
        dst->wbc = first->wbc;
        dst->bc0 = first->bc0;
        dst->wc4 = first->wc4;
        dst->bc8 = first->bc8;
        ts4_string_assign_string_88150600(&dst->scc, &first->scc);
        dst->wd8 = first->wd8;
        dst->wdc = first->wdc;
        dst->be0 = first->be0;
        dst->be1 = first->be1;
        dst->fe4 = first->fe4;
        dst->fe8 = first->fe8;
        dst->wec = first->wec;
        dst->bf0 = first->bf0;
        ++first;
        ++dst;
    }
    return dst;
}
