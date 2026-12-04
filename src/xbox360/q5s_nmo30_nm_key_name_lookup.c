/* nmo30: 0x887CF878 - map a key to a (row, column) pair and return that name word: *row = *col = 0, then
 * 0xE8A572C8 -> (0,0), 0x240F7256 -> (1,0), 0x9FA2425E -> (0,1), 0x530842C0 -> (1,1) (0 or any other key keeps
 * (0,0)); *out = word *col of the self-relative word table inside name entry *row of the self-relative 16-byte
 * table at ctx->+0x2c->+0x220 (both indices re-read from memory). Returns 1.
 * LTCG, /Oc, no context.
 * Codegen: an if/else chain inside `if (*key != 0)` with both stores in every arm (a switch becomes a binary
 * search). Two declaration pads set the name-table add order. */
typedef unsigned int u32;
typedef struct Q5sNmo30KnStr { int off; int pad[3]; } Q5sNmo30KnStr;
typedef struct Q5sNmo30KnData { char pad0[0x220]; int str_off; } Q5sNmo30KnData;
typedef struct Q5sNmo30KnCtx { char pad0[0x2c]; Q5sNmo30KnData *d; } Q5sNmo30KnCtx;
static __inline Q5sNmo30KnStr *q5s_nmo30_kn_str(Q5sNmo30KnData *d, int i)
{
    int *p = &d->str_off;
    return (Q5sNmo30KnStr *)((char *)p + (i * (int)sizeof(Q5sNmo30KnStr) + *p));
}
static __inline u32 q5s_nmo30_kn_word(Q5sNmo30KnStr *s, int j)
{
    return *(u32 *)((char *)s + (j * 4 + s->off));
}
int ts4_key_name_lookup_887CF878(Q5sNmo30KnCtx *c, u32 *key, u32 *out, int *row, int *col)
{
    int q5s_nmo30_pad0 = 0, q5s_nmo30_pad1 = 0;
    (void)q5s_nmo30_pad0; (void)q5s_nmo30_pad1;
    *row = 0;
    *col = 0;
    if (*key != 0) {
        if (*key == 0xE8A572C8) { *row = 0; *col = 0; }
        else if (*key == 0x240F7256) { *row = 1; *col = 0; }
        else if (*key == 0x9FA2425E) { *row = 0; *col = 1; }
        else if (*key == 0x530842C0) { *row = 1; *col = 1; }
    }
    *out = q5s_nmo30_kn_word(q5s_nmo30_kn_str(c->d, *row), *col);
    return 1;
}
