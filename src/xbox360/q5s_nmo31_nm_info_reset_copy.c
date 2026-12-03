/* nmo31: 0x887D42A0 clears the 0x28-byte info block at owner->dst(+0xA8)+0x198, then copies the id words and the flag bytes from src. Each copy re-reads s->dst (the stores may alias it); the clear goes through one local pointer. LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31CsInfo {
    u32 a, b, c;           /* 0x198 */
    u8 f0, f1, f2, f3, f4, f5; /* 0x1a4 */
    u8 pad[2];
    u32 d;                 /* 0x1ac */
    u32 e;                 /* 0x1b0 */
    u8 g;                  /* 0x1b4 */
    u8 pad2[3];
    u32 h;                 /* 0x1b8 */
    u8 i;                  /* 0x1bc */
} Q5sNmo31CsInfo;
typedef struct Q5sNmo31CsDst { char pad[0x198]; Q5sNmo31CsInfo info; } Q5sNmo31CsDst;
typedef struct Q5sNmo31CsSelf { char pad[0xa8]; Q5sNmo31CsDst *dst; } Q5sNmo31CsSelf;
typedef struct Q5sNmo31CsSrc {
    char pad[0x5c]; u32 d; u32 a, b, c; char pad2[0x76 - 0x6c]; u8 f0; u8 pad3; u8 f1, f2, f3, f4, f5;
} Q5sNmo31CsSrc;

void ts4_info_reset_copy_887D42A0(Q5sNmo31CsSelf *s, Q5sNmo31CsSrc *src)
{
    Q5sNmo31CsInfo *z = &s->dst->info;
    z->a = 0; z->b = 0; z->c = 0;
    z->f0 = 0; z->f1 = 0; z->f2 = 0; z->f3 = 0; z->f4 = 0; z->f5 = 0;
    z->d = 0; z->e = 0; z->g = 0; z->h = 0; z->i = 0;
    s->dst->info.a = src->a;
    s->dst->info.b = src->b;
    s->dst->info.c = src->c;
    s->dst->info.f0 = src->f0;
    s->dst->info.f1 = src->f1;
    s->dst->info.f2 = src->f2;
    s->dst->info.f3 = src->f3;
    s->dst->info.f4 = src->f4;
    s->dst->info.f5 = src->f5;
    s->dst->info.d = src->d;
}
