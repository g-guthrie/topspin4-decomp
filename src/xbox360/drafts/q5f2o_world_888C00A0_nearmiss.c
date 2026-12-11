/* nearmiss: 1 off (perm not run); 0x888C00A0, plain route, no flags. New since q5s_world_r5_888C00A0_nearmiss.c:
 * the __ull_rshift intrinsic (int count) gives the target `srwi r7,r4,2` AND the target store schedule/registers
 * (a plain `>>` gives rldicl with an unsigned count, or srwi + 10 off with an int count).  Remaining diff is the
 * operand order of the final or: target `or r11,r5,r4` (mask | dirty), ours `or r11,r4,r5`.
 * No effect on it: `|=` vs `d = m | d` vs `d = d | m`, named mask/old locals, u64* alias, inline bit()/setbit()
 * helpers (int or unsigned n), signed dirty field, C++, (u64)1 << 63 constant, 1-8 dead pad locals, no __restrict
 * (17 off), dirty statement before the float stores (19 off). */
typedef struct V4 { float x, y, z, w; } V4;
typedef unsigned __int64 u64;
typedef struct S { u64 dirty; char p[0x780 - 8]; V4 v[1]; } S;
unsigned __int64 __ull_rshift(unsigned __int64, int);
unsigned __int64 __ll_rshift(unsigned __int64, int);
#pragma intrinsic(__ull_rshift)

void f(S *__restrict s, unsigned int i, const float *__restrict v)
{
    s->v[i].x = v[0]; s->v[i].y = v[1]; s->v[i].z = v[2]; s->v[i].w = v[3];
    s->dirty |= __ull_rshift(0x8000000000000000ULL, i >> 2);
}
