/*
 * Record operator=: assign the string at +0x0c (ts4_if_call_seq_u32_off0_8819B0C8), then copy the
 * byte at +0x22, the word at +0x3c, the two one-bit flags of the byte at +0x7c (0x80 first, then 0x01,
 * each a read-modify-write that keeps the other bits) and the words at +0x68/+0x6c.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_rec_assign.c
 *          ts4_rec_assign_881E1368=0x881E1368 --flags /Oc   -> MATCH size 0x80 (ltcg)
 * Shape: MSVC for Xbox 360 puts the first-declared bitfield in the most significant bit, so the
 * 0x80 flag is the first `:1` field (declaring them LSB-first swaps the two rlwimi masks: 2 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo23RaRec {
    char pad0[0xc];
    u32 name;          /* +0x0c string handle */
    char pad10[0x12];
    u8 b22;            /* +0x22 */
    char pad23[0x19];
    u32 w3c;           /* +0x3c */
    char pad40[0x28];
    u32 w68, w6c;      /* +0x68, +0x6c */
    char pad70[0xc];
    u8 hi : 1;         /* +0x7c, mask 0x80 */
    u8 mid : 6;
    u8 lo : 1;         /* mask 0x01 */
} Q5sNmo23RaRec;

extern void ts4_if_call_seq_u32_off0_8819B0C8(u32 *dst, const u32 *src);

void ts4_rec_assign_881E1368(Q5sNmo23RaRec *self, const Q5sNmo23RaRec *src)
{
    ts4_if_call_seq_u32_off0_8819B0C8(&self->name, &src->name);
    self->b22 = src->b22;
    self->w3c = src->w3c;
    self->hi = src->hi;
    self->lo = src->lo;
    self->w68 = src->w68;
    self->w6c = src->w6c;
}
