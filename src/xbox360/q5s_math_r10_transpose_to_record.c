/* Swing_DLL.xex: copy the node's 4x4 matrix (self-relative pointer at +0xB0), transposed, into the record
 * keyed 0x4A1E4B88 of the resource (type hash 0x44F681FD) named by the 12-byte handle at +0x98. */
typedef unsigned int u32;

typedef struct Q5sMathTmHandle { u32 a, b, c; } Q5sMathTmHandle;
typedef struct Q5sMathTmMatrix { float m[4][4]; } Q5sMathTmMatrix;
typedef struct Q5sMathTmRes { char pad00[0x24]; int records; /* +0x24 record table */ } Q5sMathTmRes;
typedef struct Q5sMathTmNode {
    char pad00[0x98];
    Q5sMathTmHandle resource;   /* +0x98 */
    char padA4[0x0C];
    int matrix_rel;             /* +0xB0 self-relative, -1 = none */
} Q5sMathTmNode;

extern Q5sMathTmRes *ts4_glue_handle_resolve_88923530(u32 pool, Q5sMathTmHandle h, u32 hash);
extern Q5sMathTmMatrix *ts4_find_record_by_key_8825DF88(void *table, const u32 *key);

static __inline int Q5sMathTm_HasRel(const int *rel) { return *rel != -1; }
static __inline Q5sMathTmMatrix *Q5sMathTm_Rel(int *rel) { return (Q5sMathTmMatrix *)((char *)rel + *rel); }

/* 0x8827AE98 */
void ts4_node_matrix_transpose_to_record_8827AE98(Q5sMathTmNode *self)
{
    Q5sMathTmHandle h = self->resource;
    Q5sMathTmRes *res = ts4_glue_handle_resolve_88923530(h.c, h, 0x44F681FDu);
    u32 key = 0x4A1E4B88u;
    Q5sMathTmMatrix *out = ts4_find_record_by_key_8825DF88(&res->records, &key);
    if (out != 0 && Q5sMathTm_HasRel(&self->matrix_rel)) {
        Q5sMathTmMatrix *in = Q5sMathTm_Rel(&self->matrix_rel);
        int i, j;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                out->m[i][j] = in->m[j][i];
    }
}
