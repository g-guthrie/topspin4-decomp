/* nearmiss: 5 off; blocker: slwi p,1 must schedule before lwz count / addi p+1 (scheduler order)
 * nmo19 2026-12-03: the reload of r->data after the pos store needs the pos store to go through an
 * address-taken pointer (int *pp = &r->pos; *pp = p + 1), which took it from 16 off to 5 off.
 * Still differs in order only: the target is slwi;lwz cnt;addi p+1;addi n+1;stw pos, while ours puts addi p+1 first.
 * Tried, no better: u32 p, char* index math, ++n, separate pc pointer, nx temp, inline at()/len()
 * helpers taking &r->data (16 off), r->count++ (8 off), n = count+1 early (8 off).
 * check: run.sh <this> ts4_wreader_next_char_881A2728=0x881A2728 --flags /Oc */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sNmo18WrReader {
    u32 pad00;   /* +0x00 */
    u16 *data;   /* +0x04 wide string data; its length is the int at data - 0xC */
    int pos;     /* +0x08 */
    int cur;     /* +0x0C current character, -1 at end */
    u32 pad10;   /* +0x10 */
    int count;   /* +0x14 characters read */
    u8 eof;      /* +0x18 */
} Q5sNmo18WrReader;
#define Q5S_NMO18_WR_LEN(d) (*(const int *)((const char *)(d) - 0xC))
void ts4_wreader_next_char_881A2728(Q5sNmo18WrReader *r)
{
    if (r->pos < Q5S_NMO18_WR_LEN(r->data)) {
        int p = r->pos; int n = r->count; int *pp = &r->pos;
        *pp = p + 1;
        r->cur = r->data[p];
        r->count = n + 1;
    } else {
        r->eof = 1;
        r->cur = -1;
    }
}
