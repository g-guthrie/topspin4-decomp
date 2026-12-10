/* nearmiss: 44 off (size 0xe8 vs target 0xd4; no perm run); blocker: the target keeps rel in one register for both `rel != -1` tests and sets begin=0 at entry (li r31), end=0 after the first if; the candidate reloads rel and spills the self copy to r29 (target r28). Record layout (Mid rel at +0x1c, count +0x20; hash +4, rel +0; payload dst +0x10, src +0xc) and the callee (r3 = self, r4 = payload, f1 = value) are from the asm. */
/* Q5 K4 analyser framework: segment-table refresh (Top Spin 4, Xbox 360, Swing_DLL.xex). */
typedef unsigned int u32;

/* Swing_DLL.xex 0x8817A688: float segment lookup. r3 = context, r4 = payload, f1 = value. */
extern float ts4_segment_lookup_8817A688(void *ctx, void *payload, float x);

typedef void (*Q5K4Fn)(void *self, void *rec);

/* 8-byte record: rel points at a payload; hash selects the segment-lookup path. */
typedef struct Q5K4Rec { int rel; u32 hash; } Q5K4Rec;
typedef struct Q5K4Payload { char p0[0xc]; int src; int dst; } Q5K4Payload;
typedef struct Q5K4Mid { char p0[0x1c]; int rel; int count; } Q5K4Mid;
typedef struct Q5K4P1 { char p0[4]; Q5K4Mid *mid; } Q5K4P1;
typedef struct Q5K4Self {
    char p0[8];
    Q5K4P1 *p1;        /* +0x08 */
    char p0c[8];
    float *floats;     /* +0x14 */
    char p18[0x20];
    Q5K4Fn *tbl;       /* +0x38: one handler per record */
} Q5K4Self;

/* 0x8890E8B0: walk the rel-based record array of p1->mid; records with the magic hash refresh one float slot,
 * the rest dispatch to tbl[i] when set. */
void ts4_anlz_seg_refresh_8890E8B0(Q5K4Self *self)
{
    Q5K4Mid *m = self->p1->mid;
    Q5K4Rec *it = 0;
    Q5K4Rec *last;
    Q5K4Fn *fp;

    if (m->rel != -1)
        it = (Q5K4Rec *)((char *)&m->rel + m->rel);
    last = 0;
    if (m->rel != -1)
        last = (Q5K4Rec *)((char *)&m->rel + (m->rel + (m->count << 3)));
    fp = self->tbl;
    while (it != last) {
        if (it->hash == 0x993894c6u) {
            Q5K4Payload *pl = (Q5K4Payload *)((char *)it + it->rel);
            if (pl->dst >= 0) {
                self->floats[pl->dst] = ts4_segment_lookup_8817A688(self, pl, self->floats[pl->src]);
            }
        } else if (*fp != 0) {
            (*fp)(self, it);
        }
        it++;
        fp++;
    }
}
