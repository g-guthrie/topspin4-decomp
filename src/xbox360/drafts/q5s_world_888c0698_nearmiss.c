/* nearmiss: 36 off (same size and shape; register numbering only plus one branch target): target numbers self r10 / key-0x3d r11 / index r8 / down r9, ours self r11 / key r10 / index r9 / down r8; the target default case also jumps straight to the ok=0 block. Tried decl orders, inline key_held helper (default return 0 / return down), C++ bool helper, C++ member form, per-case inline helper (not inlined), perm_auto --targeted 381 candidates (best 35).
 * check: fn_check_ltcg.py <abs> ts4_key_latch_888C0698=0x888C0698 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5W4KeyLatch {
    char pad0[0x1c];
    u8 *held[4];        /* 0x1c..0x28 */
    u8 *latched;        /* 0x2c */
    int *latched_index; /* 0x30 */
    u8 *busy;           /* 0x34 */
} Q5W4KeyLatch;

u8 ts4_key_latch_888C0698(Q5W4KeyLatch *self, u32 key)
{
    u8 *held;
    int index = -1;
    u8 down = 0;
    u8 ok = 0;
    switch (key) {
    case 0x3d: held = self->held[0]; index = 0; break;
    case 0x40: held = self->held[1]; index = 1; break;
    case 0x42: held = self->held[2]; index = 2; break;
    case 0x43: held = self->held[3]; index = 3; break;
    default: goto done;
    }
    if (*held)
        down = 1;
done:
    ok = down && !*self->busy;
    if (ok) {
        *self->latched = 1;
        *self->latched_index = index;
        *self->busy = 1;
    }
    return ok;
}
