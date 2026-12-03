/* Swing_DLL.xex 0x887E67F8 (0x108, LTCG /Oc): step a sequence's cursor (+0x10) to the next 20-byte record of the self-relative array at +0x4 that fn_887E2770 maps to a hit. Records up to and including the current one are skipped (all of them when there is no current record). On a hit, if enter is set and the hit kind is 0xD0334418, call ts4_enter_state3_887E6478(self, 1, -1); then clear the record's +0xc, store record and hit in +0x10/+0x14 and return 1. At the end clear both and return 0. Lever: the past flag starts as p == cur with p = 0 (an addi rX,rY,0 before cntlzw), and p == cur in the loop gives subf cur - p. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34SfRec { u32 w0, w4, w8; u32 fc; u32 w10; } Q5sNmo34SfRec;
typedef struct Q5sNmo34SfHit { u32 w0; u32 kind; } Q5sNmo34SfHit;
typedef struct Q5sNmo34SfArr { int rel; u32 n; } Q5sNmo34SfArr;
typedef struct Q5sNmo34SfSeq {
    u32 w0;
    Q5sNmo34SfArr arr;          /* +0x04 */
    u32 wc;
    Q5sNmo34SfRec *cur;         /* +0x10 */
    Q5sNmo34SfHit *last;        /* +0x14 */
} Q5sNmo34SfSeq;
extern Q5sNmo34SfHit *fn_887E2770(Q5sNmo34SfRec *r);
extern u32 ts4_enter_state3_887E6478(void *self, u8 a, u32 b);
static __inline Q5sNmo34SfRec *q5s_nmo34_sf_begin(Q5sNmo34SfArr *a)
{
    Q5sNmo34SfRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34SfRec *)((char *)a + a->rel);
    return r;
}
static __inline Q5sNmo34SfRec *q5s_nmo34_sf_end(Q5sNmo34SfArr *a)
{
    Q5sNmo34SfRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34SfRec *)((char *)a + a->rel) + a->n;
    return r;
}
u8 ts4_bs_seek_next_887E67F8(void *self, Q5sNmo34SfSeq *seq, u8 enter)
{
    Q5sNmo34SfRec *cur = seq->cur;
    Q5sNmo34SfRec *p = 0;
    Q5sNmo34SfRec *e;
    u8 past = p == cur;
    p = q5s_nmo34_sf_begin(&seq->arr);
    e = q5s_nmo34_sf_end(&seq->arr);
    for (; p != e; p++) {
        if (!past) {
            past = p == cur;
        } else {
            Q5sNmo34SfHit *h = fn_887E2770(p);
            if (h) {
                if (enter && h->kind == 0xD0334418u) ts4_enter_state3_887E6478(self, 1, (u32)-1);
                p->fc = 0;
                seq->cur = p;
                seq->last = h;
                return 1;
            }
        }
    }
    seq->cur = 0;
    seq->last = 0;
    return 0;
}
