/* nearmiss: 37 off (fn_check /Oc, plain; LTCG same 37); target keeps self->x re-reads and an early r3=0 return value, and uses a branchless cntlzw/rlwinm/lwzx select for items[sel ? 0 : 1] plus a clrrwi no-op after the mode test. Tried: early-zero return var, two-branch shapes, explicit re-reads. Blocker: the select form and the clrrwi cast are not reproduced. */
typedef unsigned char u8;
typedef struct Q5SelFlag { char pad[0x14]; u8 set; } Q5SelFlag;
typedef struct Q5SelId { char pad[0xe8]; int id; } Q5SelId;
typedef struct Q5SelB { char pad[0x20]; Q5SelId *c; } Q5SelB;
typedef struct Q5SelP { char pad[0x310]; int id; char pad314[0x14]; u8 busy; } Q5SelP;
typedef struct Q5SelY { char pad[0x30]; Q5SelP *p; char pad34[0x28]; Q5SelB *b; } Q5SelY;
typedef struct Q5SelItem { char pad[0x84]; Q5SelFlag *flag; } Q5SelItem;
typedef struct Q5SelZ { char pad[0x10]; Q5SelItem **items; char pad14[0x18]; int mode; } Q5SelZ;
typedef struct Q5SelX { char pad[0x18]; Q5SelItem *sel; char pad1c[0x2c]; Q5SelY *y; Q5SelZ *z; } Q5SelX;
typedef struct Q5SelS { char pad[0x1c]; Q5SelX *x; } Q5SelS;
int ts4_selected_flag_8866BAE0(Q5SelS *self)
{
    int r = 0;
    if (self->x->y->p->busy) {
        if (self->x->y->p->id != self->x->y->b->c->id)
            return r;
        return 1;
    }
    if (self->x->z->mode != 2)
        return r;
    {
        Q5SelItem *it = self->x->z->items[self->x->sel ? 0 : 1];
        if (it->flag->set == 0)
            return r;
        return 1;
    }
}
