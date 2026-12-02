/* 0x881927C8 initializer for a small byte block: stores the owner pointer at +0x10; when the owner is non-null it
 * copies the four bytes of the by-value word argument into +0..+3 one byte at a time (the argument is spilled to its
 * home slot and read back with lbz) and zeroes the twelve bytes at +4 with a walking byte pointer (stbu loop);
 * otherwise it clears the word at +0. Both paths finish by storing the getter ts4_get_u32_off0_88185F60 at +0x14.
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
u32 ts4_get_u32_off0_88185F60(u32 a0, u32 a1, u32 a2);
typedef struct Q5sNmo16ByteBlock {
    u8 b[4];      /* +0x00 */
    u8 z[12];     /* +0x04 */
    void *owner;  /* +0x10 */
    void *getter; /* +0x14 */
} Q5sNmo16ByteBlock;
void ts4_byte_block_init_881927C8(Q5sNmo16ByteBlock *s, void *owner, u32 v)
{
    int i;
    s->owner = owner;
    if (owner) {
        const u8 *src = (const u8 *)&v;
        for (i = 0; i < 4; i++) s->b[i] = src[i];
        {
            u8 *d = s->z;
            for (i = 0; i < 12; i++) *d++ = 0;
        }
    } else {
        *(u32 *)s->b = 0;
    }
    s->getter = (void *)ts4_get_u32_off0_88185F60;
}
