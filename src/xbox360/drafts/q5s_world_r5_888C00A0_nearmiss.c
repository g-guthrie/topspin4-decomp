/* nmo4 2026-12-02: still 1 off (rldicl vs srwi). u64-typed counts ((i>>2)&63, %64, (u64), (__int64), named u32 local, i/4, 1<<63>>) keep rldicl; int-typed counts ((int), int local, (long), (u8), (u16), u64 mask local) give srwi but 10 off (store order w,y,x,z lost); all 24 store orders with int count 10-14 off; LTCG route same. */
/* nearmiss: 1 off; blocker: srwi vs rldicl shift form for a 64-bit shift count (regalloc.md C3); an int count gives srwi but reschedules (10 off). Tool/compiler-knowledge limit. */
typedef struct V4 { float x, y, z, w; } V4;
typedef struct S { unsigned __int64 dirty; char p[0x780 - 8]; V4 v[1]; } S;
void f(S *__restrict s, unsigned int i, const float *__restrict v)
{
    s->v[i].x = v[0]; s->v[i].y = v[1]; s->v[i].z = v[2]; s->v[i].w = v[3];
    { int t366 = (int)(i >> 2); s->dirty |= 0x8000000000000000ULL >> t366; }
}
