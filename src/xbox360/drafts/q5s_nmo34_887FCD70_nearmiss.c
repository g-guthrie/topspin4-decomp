/* nmo34 2026-12-03: nearmiss 9 off. Swing_DLL.xex 0x887FCD70 (LTCG /Oc): bind layout: store the handle, owner +0x1c, key +0x20,
 * reload the volatile resource +0x24 and fill the e8/e1c tables.
 * Blocker: scheduling in the prologue (target mr r10,r3 before addi r27,r31,0x30; ours loads +0x24 early), and the same
 * i*4-first operand-order family as 887FD860: target stwx r3,r28,r11 vs ours stwx r3,r11,r28, and target lwz before add r10,r29,r10.
 * Tried lb1-lb11; the permuter (915 candidates) found nothing below 9.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_bind_layout_887FCD70=0x887FCD70 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34LbH12 { u32 a, b, c; } Q5sNmo34LbH12;
typedef struct Q5sNmo34LbTab { int rel; int n; } Q5sNmo34LbTab;
typedef struct Q5sNmo34LbE8 { u32 key; u32 val; } Q5sNmo34LbE8;
typedef struct Q5sNmo34LbE1c { u32 w[6]; u32 key; } Q5sNmo34LbE1c;
typedef struct Q5sNmo34LbE20 { u32 w[8]; } Q5sNmo34LbE20;
typedef struct Q5sNmo34LbOwner { char pad[0x20]; char *f20; char pad24[4]; Q5sNmo34LbTab *f28; u32 pool; } Q5sNmo34LbOwner;
typedef struct Q5sNmo34LbRes { char pad[0xc]; Q5sNmo34LbTab items; char pad14[4]; u32 key; } Q5sNmo34LbRes;
typedef struct Q5sNmo34LbVec { u32 *first; u32 *last; } Q5sNmo34LbVec;
typedef struct Q5sNmo34LbSelf {
    char pad[0x1c];
    Q5sNmo34LbOwner *owner;  /* +0x1c */
    u32 key;                 /* +0x20 */
    Q5sNmo34LbRes *volatile res; /* +0x24 */
    Q5sNmo34LbE8 *e8;        /* +0x28 */
    Q5sNmo34LbE1c *e1c;      /* +0x2c */
    Q5sNmo34LbVec v30;       /* +0x30 */
} Q5sNmo34LbSelf;
extern void fn_88627EC0(Q5sNmo34LbSelf *self, Q5sNmo34LbH12 h);
extern Q5sNmo34LbRes *ts4_glue_handle_resolve_88923530(u32 pool, Q5sNmo34LbH12 h, u32 hash);
extern void ts4_vec_resize_val_88159370(Q5sNmo34LbVec *v, u32 n, u32 *value);
extern u32 fn_887FCC80(Q5sNmo34LbSelf *self, Q5sNmo34LbE20 *e);
extern void ts4_apply_children_887F9DC0(Q5sNmo34LbSelf *self);
static Q5sNmo34LbE20 *q5s_nmo34_lb_at20(Q5sNmo34LbTab *t, int i) { return (Q5sNmo34LbE20 *)((char *)t + t->rel) + i; }
static Q5sNmo34LbE8 *q5s_nmo34_lb_find8(Q5sNmo34LbTab *t, u32 key)
{
    Q5sNmo34LbE8 *found = 0;
    int i;
    for (i = 0; i < t->n; i++) {
        Q5sNmo34LbE8 *e = (Q5sNmo34LbE8 *)((char *)t + t->rel) + i;
        if (e->key == key) { found = e; break; }
    }
    return found;
}
static Q5sNmo34LbE1c *q5s_nmo34_lb_find1c(Q5sNmo34LbTab *t, u32 key)
{
    Q5sNmo34LbE1c *found = 0;
    int i;
    for (i = 0; i < t->n; i++) {
        Q5sNmo34LbE1c *e = (Q5sNmo34LbE1c *)((char *)t + t->rel) + i;
        if (e->key == key) { found = e; break; }
    }
    return found;
}
void ts4_bind_layout_887FCD70(Q5sNmo34LbSelf *self, Q5sNmo34LbH12 h)
{
    u32 key;
    int n, i;
    fn_88627EC0(self, h);
    self->res = ts4_glue_handle_resolve_88923530(self->owner->pool, h, 0x28C984F5);
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&self->v30, self->res->items.n, &z);
    }
    key = self->res->key;
    self->key = key;
    self->e8 = q5s_nmo34_lb_find8((Q5sNmo34LbTab *)(self->owner->f20 + 0x60), key);
    self->e1c = q5s_nmo34_lb_find1c(self->owner->f28, key);
    n = self->res->items.n;
    for (i = 0; i < n; i++)
        self->v30.first[i] = fn_887FCC80(self, q5s_nmo34_lb_at20(&self->res->items, i));
    self->res = 0;
    ts4_apply_children_887F9DC0(self);
}
