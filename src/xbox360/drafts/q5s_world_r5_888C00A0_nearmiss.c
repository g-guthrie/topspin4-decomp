/* nearmiss: 1 off; blocker: srwi vs rldicl shift form for a 64-bit shift count (regalloc.md C3); an int count gives srwi but reschedules (10 off). Tool/compiler-knowledge limit. */
typedef struct V4 { float x, y, z, w; } V4;
typedef struct S { unsigned __int64 dirty; char p[0x780 - 8]; V4 v[1]; } S;
void f(S *__restrict s, unsigned int i, const float *__restrict v)
{
    s->v[i].x = v[0]; s->v[i].y = v[1]; s->v[i].z = v[2]; s->v[i].w = v[3];
    { int t366 = (int)(i >> 2); s->dirty |= 0x8000000000000000ULL >> t366; }
}
