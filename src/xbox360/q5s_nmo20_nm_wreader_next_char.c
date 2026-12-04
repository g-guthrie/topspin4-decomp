/* Swing_DLL.xex 0x881A2728 (size 0x50): wide-string reader step. If pos is
 * below the string length (int at data - 0xC), store the character at pos in
 * cur, advance pos and count; otherwise set eof and cur = -1.
 * Matching notes: the pos store goes through an address-taken pointer and the
 * data field is read through a pointer to the field (`u16 **pd = &r->data`),
 * which gives the target's slwi-first schedule and the data reload after the
 * pos store.
 * The fn_ name is kept because q5s_nmo17_nm_reader_close_881A2658.c refers to it.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo20_nm_wreader_next_char.c
 *        fn_881A2728=0x881A2728 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sNmo20WrReader {
    u32 pad00;   /* +0x00 */
    u16 *data;   /* +0x04 wide string data; its length is the int at data - 0xC */
    int pos;     /* +0x08 */
    int cur;     /* +0x0C current character, -1 at end */
    u32 pad10;   /* +0x10 */
    int count;   /* +0x14 characters read */
    u8 eof;      /* +0x18 */
} Q5sNmo20WrReader;
#define Q5S_NMO20_WR_LEN(d) (*(const int *)((const char *)(d) - 0xC))
void fn_881A2728(Q5sNmo20WrReader *r)
{
    if (r->pos < Q5S_NMO20_WR_LEN(r->data)) {
        int p = r->pos; int n = r->count; u16 **pd = &r->data; int *pp = &r->pos;
        *pp = p + 1;
        r->cur = (*pd)[p];
        r->count = n + 1;
    } else {
        r->eof = 1;
        r->cur = -1;
    }
}
