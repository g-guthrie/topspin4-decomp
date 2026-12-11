/* Swing_DLL.xex 0x887FF268 (no xrefs): resolves the self-relative offsets of a block reached through
   o->rel18 and stores the absolute pointers (a0/a28 also get data = base + 0x40), then copies o->f4 to o->f10.
   The b5c fix-up adds (address, offset) where the others add (offset, address): that order follows the
   local-symbol number of the named base (matching-tips "period-8 pads"), so the base is a block local
   behind three unused locals. The real spelling of those locals is unknown. */
typedef struct RelA { int rel; int pad4[2]; char *data; char *base; } RelA;   /* 0x14 */
typedef struct RelB { int rel; int pad4[2]; char *ptr; } RelB;               /* 0x10 */
typedef struct Blk {
    RelA a0;     /* +0x00 */
    int pad14[5];
    RelA a28;    /* +0x28 */
    RelB b3c;    /* +0x3c */
    RelB b4c;    /* +0x4c */
    RelB b5c;    /* +0x5c */
} Blk;
typedef struct Obj { int pad0; int f4; int pad8[2]; int f10; int pad14; int rel18; } Obj;
static char *rel_get(int *p) { return (char *)p + *p; }
void ts4_anlz_block_resolve_rel_pointers_887FF268(Obj *o)
{
    Blk *b = (Blk *)rel_get(&o->rel18);
    char *q;
    char *p; p = rel_get(&b->a0.rel);
    b->a0.data = p + 0x40;
    q = rel_get(&b->a28.rel);
    b->a0.base = p;
    b->a28.data = q + 0x40;
    b->a28.base = rel_get(&b->a28.rel);
    b->b3c.ptr = rel_get(&b->b3c.rel);
    {
        int pad0 = 0; int pad1 = 0; int pad2 = 0;
        int *h5 = &b->b5c.rel;
        b->b5c.ptr = (char *)h5 + *h5;
        (void)pad0; (void)pad1; (void)pad2;
    }
    b->b4c.ptr = rel_get(&b->b4c.rel);
    { int f4 = o->f4; o->f10 = f4; }
}
