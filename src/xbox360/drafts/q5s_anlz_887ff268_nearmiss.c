/* nmo 2026-12-02: address-taken local for the b5c rel (`int r; int *pr = &r; *pr = ...`, the lever that fixed 0x887FAA48): with &b->b5c.rel written at the use it un-hoists the address temps (23 off); with a named `int *a = &b->b5c.rel` first it stays 1 off (same add). */
/* nearmiss: 1 off; only `add r8,r7,r10` (target: hoisted &b->b5c first, loaded rel second) vs ours
   `add r8,r10,r7` for the b5c fix-up. Blocker: operand order follows symbol numbering of the hoisted address
   temps (the same flip happened for b3c when `q` was declared before `p` and when the f4 copy got a block local);
   pads 0-9 (operand_order_pad), `*p + (char*)p` forms, fixB() inline, block locals, perm_auto (854 + 463
   candidates) leave this one add. Odds improve with the shared self-relative pointer helper type once its real
   spelling is recovered from another matched fix-up in this family.
   0x887FF268 (no xrefs): resolves the self-relative offsets of a block reached through o->rel18 and stores the
   absolute pointers (a0/a28 also get data = base + 0x40), then copies o->f4 to o->f10. */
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
void fn_887FF268(Obj *o)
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
    b->b5c.ptr = rel_get(&b->b5c.rel);
    b->b4c.ptr = rel_get(&b->b4c.rel);
    { int t317 = o->f4; o->f10 = t317; }
}
