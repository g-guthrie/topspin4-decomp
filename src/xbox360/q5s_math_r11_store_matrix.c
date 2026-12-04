/* q5s math: write a 4x4 float matrix into four XData rows (Swing_DLL.xex 0x8863CF38).
 * The record of type 0x44F681FD behind the handle at +0x98 holds four float[4] rows found by key. */
typedef unsigned int u32;

typedef struct Q5sMathSm_Handle { u32 a, b, c; } Q5sMathSm_Handle;
typedef struct Q5sMathSm_Self {
    char pad00[0x98];
    Q5sMathSm_Handle handle;   /* +0x98 */
    char pada4[4];
    float m[4][4];             /* +0xA8 */
} Q5sMathSm_Self;

extern void *ts4_glue_handle_resolve_88923530(u32 pool, Q5sMathSm_Handle h, u32 type_hash);
extern float *ts4_find_record_by_key_8825DF30(void *record, u32 *key);

/* 0x8863CF38 */
void ts4_math_store_matrix_rows_8863CF38(Q5sMathSm_Self *self)
{
    Q5sMathSm_Handle h = self->handle;
    void *rec = ts4_glue_handle_resolve_88923530(h.c, h, 0x44F681FD);
    u32 key;
    float *r0, *r1, *r2, *r3;
    key = 0xA0508667;
    r0 = ts4_find_record_by_key_8825DF30(rec, &key);
    key = 0xD757B6F1;
    r1 = ts4_find_record_by_key_8825DF30(rec, &key);
    key = 0x4E5EE74B;
    r2 = ts4_find_record_by_key_8825DF30(rec, &key);
    key = 0x3959D7DD;
    r3 = ts4_find_record_by_key_8825DF30(rec, &key);
    r0[0] = self->m[0][0];
    r0[1] = self->m[0][1];
    r0[2] = self->m[0][2];
    r0[3] = self->m[0][3];
    r1[0] = self->m[1][0];
    r1[1] = self->m[1][1];
    r1[2] = self->m[1][2];
    r1[3] = self->m[1][3];
    r2[0] = self->m[2][0];
    r2[1] = self->m[2][1];
    r2[2] = self->m[2][2];
    r2[3] = self->m[2][3];
    r3[0] = self->m[3][0];
    r3[1] = self->m[3][1];
    r3[2] = self->m[3][2];
    r3[3] = self->m[3][3];
}
