/* nearmiss (nmo3 2026-12-02): 0x88608000 10 off on LTCG /Oc: the lis/addi/lfs of the scale constant
 * (g_ts4_script_constants + 0xdc) is scheduled earlier than in the target.
 * Body: xorshift + LCG (x 0x10DCD) step of the generator state at +4/+8, then (float)(u64)(y ^ x) * constant.
 * Tried: statement orders, calling/inlining ts4_xorshift_lcg_next_88606068 (context d2d_misc_88603598.c),
 * operand order, a float local, division form, a C++ member, /O1 /O2 /Ox. Scratch: work/q5/tmp_nm/nmo3/rng*.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
extern const float g_ts4_script_constants[];
typedef struct Q5sNmo3Rng { u8 pad[4]; u32 a; u32 b; } Q5sNmo3Rng;
extern u32 ts4_xorshift_lcg_next_88606068(Q5sNmo3Rng *r);

float ts4_rng_unit_88608000(Q5sNmo3Rng *r)
{
    return (float)(u64)ts4_xorshift_lcg_next_88606068(r) * g_ts4_script_constants[0xdc / 4];
}
