/* Swing 8866BAE0. Four register differences at +0x30..+0x3C with /Oc.
 * The caller uses a separate link context so the first result survives in r5. */
typedef unsigned char u8;
typedef struct Q5SelFlag { char pad[0x14]; u8 set; } Q5SelFlag;
typedef struct Q5SelId { char pad[0xe8]; int id; } Q5SelId;
typedef struct Q5SelB { char pad[0x20]; Q5SelId *c; } Q5SelB;
typedef struct Q5SelP { char pad[0x310]; int id; char pad314[0x14]; u8 busy; } Q5SelP;
typedef struct Q5SelY { char pad[0x30]; Q5SelP *p; char pad34[0x28]; Q5SelB *b; } Q5SelY;
typedef struct Q5SelItem { char pad[0x84]; Q5SelFlag *flag; } Q5SelItem;
typedef struct Q5SelZ { char pad[0x10]; Q5SelItem **items; char pad14[0x18]; int mode; } Q5SelZ;
typedef struct Q5SelX { char pad[0x18]; int sel; char pad1c[0x2c]; Q5SelY *y; Q5SelZ *z; } Q5SelX;
typedef struct Q5SelS { char pad[0x1c]; Q5SelX *x; } Q5SelS;
int ts4_selected_flag_8866BAE0(Q5SelS *self)
{
    Q5SelX *x = self->x;
    Q5SelZ *team;
    Q5SelItem *item;
    int result = 0;
    if (x->y->p->busy) {
        if (self->x->y->p->id == self->x->y->b->c->id)
            result = 1;
    } else if (self->x->z->mode == 2) {
        /* The original partner accessor rechecks doubles mode and
         * falls back to the same player outside doubles. */
        team = x->z;
        if (team->mode == 2)
            item = team->items[x->sel == 0];
        else
            item = (Q5SelItem *)x;
        if (item->flag->set)
            result = 1;
    }
    return result;
}
