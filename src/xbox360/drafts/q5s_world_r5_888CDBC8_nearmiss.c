/* nearmiss: 4 off at 0x888CDBC8; target keeps a clrrwi rX,rX,0 pointer copy (codegen-idioms PARTIAL clrrwi, unreproduced); perm_auto 184 candidates no gain */
typedef unsigned int u32;
typedef struct Q5RelIds { int off; u32 count; } Q5RelIds;
typedef struct Q5RelHead { int off; } Q5RelHead;
typedef struct Q5IdOwner { char pad[0x8c]; Q5RelHead ids; } Q5IdOwner;
static __inline Q5RelIds *q5_ids(Q5RelHead *h) { return (Q5RelIds *)((char *)h + h->off); }
static __forceinline u32 *q5_ids_end(Q5RelIds *a)
{
    u32 *e = 0;
    if (a->off != -1)
        e = (u32 *)((char *)a + (a->count * 4 + a->off));
    return e;
}
static __forceinline u32 *q5_ids_begin(Q5RelIds *a)
{
    u32 *b = 0;
    if (a->off != -1)
        b = (u32 *)((char *)a + a->off);
    return b;
}
int ids_contain(Q5IdOwner *self, u32 id)
{
    Q5RelHead *h = &self->ids;
    Q5RelIds *a;
    u32 *e, *p;
    int r = 0;
    if (h->off == -1)
        return r;
    a = q5_ids(h);
    e = q5_ids_end(a);
    for (p = q5_ids_begin(a); e != p; p++)
        if (id == *p) { r = 1; break; }
    return r;
}
