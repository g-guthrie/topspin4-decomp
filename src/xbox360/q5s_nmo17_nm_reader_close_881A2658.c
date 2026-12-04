/* 0x881A2658: close a character reader {next-char callback, string handle at +4, pos, cur, ..., count, eof}: when
 * the callback is the narrow reader (ts4_if_get_u32_off4_881A26D8) or the wide reader (fn_881A2728) release the
 * string handle, then mark the reader finished and clear the callback. The narrow and wide string releases had
 * identical bodies folded by the linker (/OPT:ICF) to 0x881A2570; the second call uses the reviewed alias
 * ts4_call_seq_u32_off0_881A2570_icf_b (config/54540859/icf_aliases.json, as in q5s_icf_variant_reset.c),
 * otherwise cl tail-merges the two calls. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sNmo17RrReader Q5sNmo17RrReader;
struct Q5sNmo17RrReader {
    void (*next)(Q5sNmo17RrReader *self); /* +0x00 */
    u32 str;                              /* +0x04 string handle */
    int pos;                              /* +0x08 */
    int cur;                              /* +0x0C */
    int f10;                              /* +0x10 */
    int count;                            /* +0x14 */
    u8 eof;                               /* +0x18 */
    u8 f19;                               /* +0x19 */
};
void ts4_if_get_u32_off4_881A26D8(Q5sNmo17RrReader *self);
void fn_881A2728(Q5sNmo17RrReader *self);
void ts4_call_seq_u32_off0_881A2570(void *p);
void ts4_call_seq_u32_off0_881A2570_icf_b(void *p);
void ts4_reader_close_881A2658(Q5sNmo17RrReader *r)
{
    if (r->next == ts4_if_get_u32_off4_881A26D8)
        ts4_call_seq_u32_off0_881A2570(&r->str);
    else if (r->next == fn_881A2728)
        ts4_call_seq_u32_off0_881A2570_icf_b(&r->str);
    r->eof = 1;
    r->f10 = 1;
    r->count = 0;
    r->f19 = 1;
    r->next = 0;
}
