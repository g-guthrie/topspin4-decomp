/* 0x88269C18: reset a 0x134-byte block: clear the 70 words at +0x0C..+0x120 and the three at +0x128..+0x130,
 * set the float at +0x124 to 0.0f (the pooled literal at 0x8814B440). The header words +0x0..+0x8 stay. */
typedef unsigned int u32;

typedef struct EngZeroBlock {
    u32 hdr[3];   /* +0x000 untouched */
    u32 w[70];    /* +0x00C */
    float f124;   /* +0x124 */
    u32 t[3];     /* +0x128 */
} EngZeroBlock;

void ts4_zero_block_reset_88269C18(EngZeroBlock *self)
{
    self->w[0] = 0;
    self->w[1] = 0;
    self->w[2] = 0;
    self->w[3] = 0;
    self->w[4] = 0;
    self->w[5] = 0;
    self->w[6] = 0;
    self->w[7] = 0;
    self->w[8] = 0;
    self->w[9] = 0;
    self->w[10] = 0;
    self->w[11] = 0;
    self->w[12] = 0;
    self->w[13] = 0;
    self->w[14] = 0;
    self->w[15] = 0;
    self->w[16] = 0;
    self->w[17] = 0;
    self->w[18] = 0;
    self->w[19] = 0;
    self->w[20] = 0;
    self->w[21] = 0;
    self->w[22] = 0;
    self->w[23] = 0;
    self->w[24] = 0;
    self->w[25] = 0;
    self->w[26] = 0;
    self->w[27] = 0;
    self->w[28] = 0;
    self->w[29] = 0;
    self->w[30] = 0;
    self->w[31] = 0;
    self->w[32] = 0;
    self->w[33] = 0;
    self->w[34] = 0;
    self->w[35] = 0;
    self->w[36] = 0;
    self->w[37] = 0;
    self->w[38] = 0;
    self->w[39] = 0;
    self->w[40] = 0;
    self->w[41] = 0;
    self->w[42] = 0;
    self->w[43] = 0;
    self->w[44] = 0;
    self->w[45] = 0;
    self->w[46] = 0;
    self->w[47] = 0;
    self->w[48] = 0;
    self->w[49] = 0;
    self->w[50] = 0;
    self->w[51] = 0;
    self->w[52] = 0;
    self->w[53] = 0;
    self->w[54] = 0;
    self->w[55] = 0;
    self->w[56] = 0;
    self->w[57] = 0;
    self->w[58] = 0;
    self->w[59] = 0;
    self->w[60] = 0;
    self->w[61] = 0;
    self->w[62] = 0;
    self->w[63] = 0;
    self->w[64] = 0;
    self->w[65] = 0;
    self->w[66] = 0;
    self->w[67] = 0;
    self->w[68] = 0;
    self->w[69] = 0;
    self->f124 = 0.0f;
    self->t[0] = 0;
    self->t[1] = 0;
    self->t[2] = 0;
}
