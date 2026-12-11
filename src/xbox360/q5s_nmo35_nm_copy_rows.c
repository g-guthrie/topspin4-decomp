/* Swing_DLL.xex 0x88800600 (0x94, LTCG /Oc): walk the owner's item-pointer vector (+0x1c begin, +0x20 end; end read
 * first, `end != it`); for each item whose byte +0x8c8 is set, copy n (= +0x9c) 64-byte rows from +0xa4 into the
 * self-relative table at root+0x28 and from +0xac into the table at root+0 (root = +0xb0) with fn_8857ACB8
 * (dst, src, bytes). Lever: the copy goes through an inline helper taking (table, src, n), so src and n are loaded
 * before the table's begin is resolved; calling fn_8857ACB8 directly resolves begin first (16 off). */
typedef unsigned int u32;
typedef unsigned char u8;
extern void *fn_8857ACB8(void *dst, const void *src, u32 n);
typedef struct Q5sNmo35CpRel { int off; u32 count; } Q5sNmo35CpRel;
typedef struct Q5sNmo35CpRoot { Q5sNmo35CpRel t0; char pad8[0x20]; Q5sNmo35CpRel t28; } Q5sNmo35CpRoot;
typedef struct Q5sNmo35CpItem {
    char pad0[0x9c];
    u32 n;
    u32 fa0;
    const void *src_a4;
    u32 fa8;
    const void *src_ac;
    Q5sNmo35CpRoot *root;
    char padb4[0x8c8 - 0xb4];
    u8 dirty;
} Q5sNmo35CpItem;
typedef struct Q5sNmo35CpOwner { char pad0[0x1c]; Q5sNmo35CpItem **begin; Q5sNmo35CpItem **end; } Q5sNmo35CpOwner;
static __inline void *q5s_nmo35_cp_begin(Q5sNmo35CpRel *t)
{
    char *p = 0;
    if (t->off != -1)
        p = (char *)t + t->off;
    return p;
}
static __inline void q5s_nmo35_cp_rows(Q5sNmo35CpRel *t, const void *src, u32 n)
{
    fn_8857ACB8(q5s_nmo35_cp_begin(t), src, n * 64);
}
void ts4_copy_dirty_rows_88800600(Q5sNmo35CpOwner *o)
{
    Q5sNmo35CpItem **end = o->end;
    Q5sNmo35CpItem **it = o->begin;
    for (; end != it; it++) {
        Q5sNmo35CpItem *p = *it;
        if (p->dirty) {
            q5s_nmo35_cp_rows(&p->root->t28, p->src_a4, p->n);
            q5s_nmo35_cp_rows(&p->root->t0, p->src_ac, p->n);
        }
    }
}
