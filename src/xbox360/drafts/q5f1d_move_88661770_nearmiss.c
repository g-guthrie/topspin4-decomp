/* nearmiss: 29 off (perm best 29); blocker: in the hand-unrolled loop the target hoists the inner offset load as `lwzx r4,r10,r7` and adds (off + rel) + a, ours keeps the load in the loop with (rel + off); the count sits in r3 (ours r4); 5 add-order flips in the nine fill calls. A fresh `__restrict` header pointer per block gives the target reloads of the outer offset. Natural loops (compiler unrolling) give three bases instead of one. */
typedef struct Q5f1dRel { int rel; } Q5f1dRel;
typedef struct Q5f1dHdr { int rel; int count; } Q5f1dHdr;
typedef struct Q5f1dRec24 { char pad0[0x14]; float f14; } Q5f1dRec24;
typedef struct Q5f1dBlk { char pad0[0x90]; Q5f1dRel h90; Q5f1dRel h94; } Q5f1dBlk;
typedef struct Q5f1dRvSelf { char pad0[0x28]; Q5f1dBlk *blk; } Q5f1dRvSelf;
extern float g_ts4_event_value;
extern void ts4_fill_f4_886616D0(Q5f1dHdr *h);

static __inline void *q5f1d_rel(Q5f1dRel *r)
{
    return (char *)r + r->rel;
}

void ts4_reset_values_88661770(Q5f1dRvSelf *self)
{
    Q5f1dBlk *blk = self->blk;
    float zero = g_ts4_event_value;
    int i;
    int n = ((Q5f1dHdr *)q5f1d_rel(&blk->h90))->count;

    i = 0;
    if (n >= 4) {
        Q5f1dRel *__restrict h = &blk->h90;
        Q5f1dHdr *a = (Q5f1dHdr *)q5f1d_rel(h);
        int lim = n - 3;
        int off = 0;
        do {
            Q5f1dHdr *a2 = (Q5f1dHdr *)q5f1d_rel(h);
            Q5f1dRec24 *e = (Q5f1dRec24 *)((char *)a2 + (off + a2->rel));
            i += 4;
            off += 0x60;
            e[0].f14 = zero;
            e[1].f14 = zero;
            e[2].f14 = zero;
            e[3].f14 = zero;
        } while (i < lim);
    }
    if (i < n) {
        Q5f1dRel *__restrict h = &blk->h90;
        Q5f1dHdr *a = (Q5f1dHdr *)q5f1d_rel(h);
        int cnt = n - i;
        int off = i * 24;
        do {
            Q5f1dRec24 *e = (Q5f1dRec24 *)((char *)a + (off + a->rel));
            off += 24;
            e->f14 = zero;
        } while (--cnt != 0);
    }
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&blk->h94))[0]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[1]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[2]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[3]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[4]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[5]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[6]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[7]));
    ts4_fill_f4_886616D0((Q5f1dHdr *)q5f1d_rel(&((Q5f1dRel *)q5f1d_rel(&self->blk->h94))[8]));
}
