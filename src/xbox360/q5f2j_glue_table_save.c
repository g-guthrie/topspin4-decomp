/* Swing_DLL.xex 0x88871040 (glue): save a table object: write the four tag bytes at lbl_88C6D0D8 one at a
 * time, the element counts of the 0x18-byte vector (+0x0) and the 0x30-byte vector (+0x1C), then the body
 * through ts4_glue_table_serialize_88870DB0. Returns 1. Plain route. */
typedef unsigned int u32;
typedef struct Q5f2jTsStream Q5f2jTsStream;
struct Q5f2jTsStreamVt { void *s[4]; void (*io)(Q5f2jTsStream *, void *, u32); };
struct Q5f2jTsStream { struct Q5f2jTsStreamVt *vt; };
typedef struct Q5f2jTsRow { char b[0x18]; } Q5f2jTsRow;
typedef struct Q5f2jTsRec { char b[0x30]; } Q5f2jTsRec;
typedef struct Q5f2jTsSelf {
    Q5f2jTsRow *rows, *rows_mid, *rows_last;
    char pc[0x10];
    Q5f2jTsRec *recs, *recs_mid, *recs_last;
} Q5f2jTsSelf;
extern char lbl_88C6D0D8[];
extern int ts4_glue_table_serialize_88870DB0(Q5f2jTsSelf *self, Q5f2jTsStream *s);
int ts4_glue_table_save_88871040(Q5f2jTsSelf *self, Q5f2jTsStream *s);

int ts4_glue_table_save_88871040(Q5f2jTsSelf *self, Q5f2jTsStream *s)
{
    int rows, recs;
    int i;
    for (i = 0; i < 4; ++i)
        s->vt->io(s, &lbl_88C6D0D8[i], 1);
    recs = self->recs_last - self->recs;
    rows = self->rows_last - self->rows;
    s->vt->io(s, &rows, 4);
    s->vt->io(s, &recs, 4);
    ts4_glue_table_serialize_88870DB0(self, s);
    return 1;
}
