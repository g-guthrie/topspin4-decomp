/* 0x881F8DF8: initialise the five 0x38-byte volume bands of a block (eng subsystem, Q5S round 3).
 * Each band gets the same defaults: counters 16 / 10 / 17 / 38 and three tuning floats from the script constants
 * (0.75, 0.25, 2.25: g_ts4_script_constants entries 168, 167 and 509). */
typedef unsigned int u32;


typedef struct EngVolBand {
    u32 a0;      /* +0x00 */
    u32 a4;      /* +0x04 */
    u32 n8;      /* +0x08 = 16 */
    u32 nc;      /* +0x0C = 10 */
    u32 a10;     /* +0x10 */
    u32 a14;     /* +0x14 */
    u32 a18;     /* +0x18 */
    u32 n1c;     /* +0x1C = 17 */
    float f20;   /* +0x20 */
    float f24;   /* +0x24 */
    float f28;   /* +0x28 */
    u32 n2c;     /* +0x2C = 38 */
    u32 a30;     /* +0x30 */
    u32 a34;     /* +0x34 */
} EngVolBand;

typedef struct EngVolBands { EngVolBand band[5]; } EngVolBands;

static __inline void eng_vol_band_init(EngVolBand *b)
{
    b->f20 = 0.75f;
    b->f24 = 0.25f;
    b->a0 = 0;
    b->f28 = 2.25f;
    b->a4 = 0;
    b->a10 = 0;
    b->a14 = 0;
    b->a18 = 0;
    b->n1c = 17;
    b->a34 = 0;
    b->n2c = 38;
    b->a30 = 0;
    b->nc = 10;
    b->n8 = 16;
}

void ts4_vol_bands_init_881F8DF8(EngVolBands *self)
{
    int i;
    for (i = 0; i < 5; i++)
        eng_vol_band_init(&self->band[i]);
}
