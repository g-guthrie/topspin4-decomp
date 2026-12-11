/* Swing_DLL.xex 0x887E2EF8 (0xf0, LTCG /Oc): walk the 20-byte records of the self-relative array at +0x4 (rel -1 = empty, count at +0x8) backwards from the last one, mapping each through fn_887E2770, until the result equals the last hit (+0x14). A hit of kind 0x5E1C87F3 stops with 0; a hit of kind 0xD0334418 clears the record's +0xc, stores the record in +0x10 and the hit in +0x14 and returns 1; reaching the first record returns 0. Lever: the begin/end helpers are written as r = 0; if (rel != -1) r = ...; (a ?: ternary gives the branch-over layout). */
typedef unsigned int u32;
typedef struct Q5sNmo34BsRec { u32 w0, w4, w8; u32 fc; u32 w10; } Q5sNmo34BsRec;
typedef struct Q5sNmo34BsHit { u32 w0; u32 kind; } Q5sNmo34BsHit;
typedef struct Q5sNmo34BsArr { int rel; u32 n; } Q5sNmo34BsArr;
typedef struct Q5sNmo34BsSelf {
    u32 w0;
    Q5sNmo34BsArr arr;          /* +0x04 */
    u32 wc;
    Q5sNmo34BsRec *cur;         /* +0x10 */
    Q5sNmo34BsHit *last;        /* +0x14 */
} Q5sNmo34BsSelf;
extern Q5sNmo34BsHit *fn_887E2770(Q5sNmo34BsRec *r);
static __inline Q5sNmo34BsRec *q5s_nmo34_bs_begin(Q5sNmo34BsArr *a)
{
    Q5sNmo34BsRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34BsRec *)((char *)a + a->rel);
    return r;
}
static __inline Q5sNmo34BsRec *q5s_nmo34_bs_end(Q5sNmo34BsArr *a)
{
    Q5sNmo34BsRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34BsRec *)((char *)a + a->rel) + a->n;
    return r;
}
u32 ts4_bs_seek_back_887E2EF8(Q5sNmo34BsSelf *self)
{
    if (self->arr.n > 0) {
        Q5sNmo34BsRec *p = q5s_nmo34_bs_end(&self->arr) - 1;
        Q5sNmo34BsHit *h = fn_887E2770(p);
        while (self->last != h) {
            if (h) {
                if (h->kind == 0x5E1C87F3u) return 0;
                if (h->kind == 0xD0334418u) {
                    p->fc = 0;
                    self->cur = p;
                    self->last = h;
                    return 1;
                }
            }
            if (p == q5s_nmo34_bs_begin(&self->arr)) return 0;
            p--;
            h = fn_887E2770(p);
        }
    }
    return 0;
}
