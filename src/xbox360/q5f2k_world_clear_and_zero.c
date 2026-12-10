/* Swing_DLL.xex 0x888C4160 (world): empty the 0x1c-byte record vector at +0xc by erasing its first
 * element until none is left (ts4_rec1c_copy_88185878 moves the tail down), then zero the vec3 at
 * self->top->mid->tgt + 0xc. Byte-exact replacement for the equivalent-tier version in
 * eq_q5_gameplay_small_f.c (same name).
 * Route: plain /Oc. Codegen note: the zeroed vec3 is a sub-struct and the setter takes its
 * address (&tgt->pos); with a setter taking the enclosing object the last pointer is allocated
 * to r8 instead of reusing r11 (4 off). */
typedef unsigned int u32;
typedef struct Q5f2kCzRec { char b[0x1c]; } Q5f2kCzRec;
typedef struct Q5f2kCzVec { Q5f2kCzRec *begin; Q5f2kCzRec *end; } Q5f2kCzVec;
typedef struct Q5f2kCzV3 { float x, y, z; } Q5f2kCzV3;
typedef struct Q5f2kCzTgt { char p[0xc]; Q5f2kCzV3 pos; } Q5f2kCzTgt;
typedef struct Q5f2kCzMid { char p[0x10]; Q5f2kCzTgt *tgt; } Q5f2kCzMid;
typedef struct Q5f2kCzTop { char p[0x44]; Q5f2kCzMid *mid; } Q5f2kCzTop;
typedef struct Q5f2kCzSelf { u32 w0; Q5f2kCzTop *top; char p8[4]; Q5f2kCzVec v; } Q5f2kCzSelf;
extern Q5f2kCzRec *ts4_rec1c_copy_88185878(Q5f2kCzRec *first, Q5f2kCzRec *last, Q5f2kCzRec *dest);
extern const float lbl_8814B440;
static __inline void q5f2k_cz_set3(Q5f2kCzV3 *t, float x, float y, float z)
{
    t->x = x;
    t->y = y;
    t->z = z;
}
void ts4_clear_and_zero_888C4160(Q5f2kCzSelf *self)
{
    Q5f2kCzVec *v = &self->v;
    while (v->end - v->begin != 0) {
        Q5f2kCzRec *b = v->begin;
        if (b + 1 != v->end)
            ts4_rec1c_copy_88185878(b + 1, v->end, b);
        v->end--;
    }
    q5f2k_cz_set3(&self->top->mid->tgt->pos, lbl_8814B440, lbl_8814B440, lbl_8814B440);
}
