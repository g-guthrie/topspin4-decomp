/* Swing_DLL.xex 0x88801A00 (0xac, LTCG /Oc): append a {k1, k2, index} row to the owner's sub-object (+0x1c) row
 * table (vtable slot 19 (+0x4c) with 0): if the 16-byte row at the current count (+0xc) is free (first word 0),
 * store *k1, *k2 and the index of *k2 in the key table (vtable slot 18 (+0x48) with 0, then
 * ts4_reltbl_index_of_e10_88800E40), and bump the count. Lever: the row byte offset `bo = n * 16` is a named local
 * and each row access re-resolves `t + t->off + bo` through an inline accessor, with the index computed into a local
 * before its store; indexing by n (or computing the store target before the call) costs an extra saved register
 * (30 off). */
typedef unsigned int u32;
typedef struct Q5sNmo35PEnt { u32 a; u32 b; int c; u32 d; } Q5sNmo35PEnt;
typedef struct Q5sNmo35PTbl { int off; u32 f4; u32 f8; u32 n; } Q5sNmo35PTbl;
typedef struct Q5sNmo35PHdr { int off; u32 count; } Q5sNmo35PHdr;
typedef struct Q5sNmo35PSub Q5sNmo35PSub;
typedef struct Q5sNmo35PSubVt {
    void *s[18];
    Q5sNmo35PHdr *(*keys)(Q5sNmo35PSub *s, int i);
    Q5sNmo35PTbl *(*rows)(Q5sNmo35PSub *s, int i);
} Q5sNmo35PSubVt;
struct Q5sNmo35PSub { Q5sNmo35PSubVt *vt; };
typedef struct Q5sNmo35POwner { char pad[0x1c]; Q5sNmo35PSub sub; } Q5sNmo35POwner;
extern int ts4_reltbl_index_of_e10_88800E40(Q5sNmo35PHdr *h, u32 *key);
static __inline Q5sNmo35PEnt *q5s_nmo35_pent(Q5sNmo35PTbl *t, u32 bo)
{
    return (Q5sNmo35PEnt *)((char *)t + t->off + bo);
}
void ts4_reltbl_push_pair_88801A00(Q5sNmo35POwner *o, u32 *k1, u32 *k2)
{
    Q5sNmo35PSub *s = &o->sub;
    Q5sNmo35PTbl *t = s->vt->rows(s, 0);
    u32 n = t->n;
    u32 bo = n * 16;
    if (q5s_nmo35_pent(t, bo)->a == 0) {
        int idx;
        q5s_nmo35_pent(t, bo)->a = *k1;
        q5s_nmo35_pent(t, bo)->b = *k2;
        idx = ts4_reltbl_index_of_e10_88800E40(s->vt->keys(s, 0), k2);
        q5s_nmo35_pent(t, bo)->c = idx;
        t->n = n + 1;
    }
}
