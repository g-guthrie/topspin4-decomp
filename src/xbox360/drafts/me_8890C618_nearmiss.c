/* nmo2 2026-12-02: still 1 off. Union form (all[i + 0x178] with pending[] at +0: reproduces the stfsx/stfs address split exactly) keeps rldicl for every unsigned count (u32 local, & 63, /4, (u64)i>>2, (u32) cast, ~(~0>>1)>>, explicit d=m|d); every int count (local first, mask first, (int)&63, ushort, 1ULL<<63) gives srwi but 10 off (one fewer vreg: li r7 vs r8, stores y,z,w,x). All 24 store orders with the int count: best 10. LTCG + pp1 primer same results. */
/* 0x8890C618: stores the 4-float vector v into slot i of the 16-byte array at +0x1780 and sets bit (63 - i/4) of the 64-bit dirty mask at +0x8. */
/* Near-miss on /Oc (agAB): 1 instruction off at +0x2C. The target computes the shift count with srwi r7,r4,2; this source zero-extends to 64 bits instead (rldicl r7,r4,62,34). */
/* nearmiss: 1 off (nmF, 2026-11-24); blocker: every srwi-producing count (`(int)(i>>2)`, `(int)i>>2`, signed/short/char casts, int parameter with `(unsigned)i>>2` cast to int, C++ member form) re-schedules the four float stores (best 10 off over 120 store/dirty orders and struct-copy/array/pointer store forms); every unsigned-count form (u64 local, `/4`, masks, `|0`) keeps rldicl. Same blocker as 0x888C00A0. */
typedef struct V4 { float x, y, z, w; } V4;
typedef struct S { char p0[8]; unsigned __int64 dirty; char p[0x1780 - 0x10]; V4 v[1]; } S;
void fn_8890C618(S *__restrict s, unsigned int i, const float *__restrict v)
{
    s->v[i].x = v[0];
    s->v[i].y = v[1];
    s->v[i].z = v[2];
    s->v[i].w = v[3];
    s->dirty |= 0x8000000000000000ULL >> (i >> 2);
}
