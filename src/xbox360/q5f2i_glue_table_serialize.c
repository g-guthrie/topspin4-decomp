/* Swing_DLL.xex 0x88870DB0 (glue): serialize a table object through a stream (vslot 4: io(ptr, size)).
 * Header: flag byte +0x54, count +0x58, then two locals (count, count * stride(+0x18)), a zero word twice,
 * and the words at +0x6C, +0x70, +0x74, +0x7C, +0x80; then the four parts (self, +0xC, +0x1C, +0x2C) are
 * serialized by 88870968 / 88870328 / 88870430 / 88870668. Returns 1. Plain route.
 * Codegen note: count and stride are read into block locals before either stack word is written
 * (`count = self->f58; total = self->f18 * count;` reuses r11 for the product: 34 register diffs). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iSsStream Q5f2iSsStream;
struct Q5f2iSsStreamVt { void *s[4]; void (*io)(Q5f2iSsStream *, void *, u32); };
struct Q5f2iSsStream { struct Q5f2iSsStreamVt *vt; };
typedef struct Q5f2iSsSelf {
    char p0[0xc];
    char fc[0xc];
    int f18;
    char f1c[0x10];
    char f2c[0x28];
    u8 f54; char p55[3];
    int f58;
    char p5c[8];
    int f64, f68, f6c, f70, f74, f78, f7c, f80;
} Q5f2iSsSelf;
extern void ts4_ring_visit_88870968(Q5f2iSsSelf *self, Q5f2iSsStream *s, int *a, int *n);
extern void ts4_ring_write_out_88870328(void *part, Q5f2iSsStream *s, int *a, int *n);
extern void ts4_glue_reclist_save_range_88870430(void *part, Q5f2iSsStream *s, int *a, int *n);
extern void ts4_glue_bloblist_save_88870668(void *part, Q5f2iSsStream *s);
int ts4_glue_table_serialize_88870DB0(Q5f2iSsSelf *self, Q5f2iSsStream *s);

int ts4_glue_table_serialize_88870DB0(Q5f2iSsSelf *self, Q5f2iSsStream *s)
{
    int zero, count, total;
    s->vt->io(s, &self->f54, 1);
    s->vt->io(s, &self->f58, 4);
    { int n = self->f58; int w = self->f18; count = n; total = w * n; }
    s->vt->io(s, &count, 4);
    s->vt->io(s, &total, 4);
    zero = 0;
    s->vt->io(s, &zero, 4);
    s->vt->io(s, &zero, 4);
    s->vt->io(s, &self->f6c, 4);
    s->vt->io(s, &self->f70, 4);
    s->vt->io(s, &self->f74, 4);
    s->vt->io(s, &self->f7c, 4);
    s->vt->io(s, &self->f80, 4);
    ts4_ring_visit_88870968(self, s, &self->f64, &self->f58);
    ts4_ring_write_out_88870328(self->fc, s, &self->f68, &self->f58);
    ts4_glue_reclist_save_range_88870430(self->f1c, s, &self->f64, &self->f58);
    ts4_glue_bloblist_save_88870668(self->f2c, s);
    return 1;
}
