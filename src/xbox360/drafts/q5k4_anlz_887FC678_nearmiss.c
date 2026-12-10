/* nearmiss: 14 off (perm_auto best 15); blocker: MSVC schedules the 0x14/0x18/0x1c zero stores after the vtable store (lbl_880E3E3C) and picks r28/r29/r30 for the 0x44/0x50/0x5c addresses in a different order than the target; pointer locals pv50/pv5c/pf44 declared in target order fix the register numbers but not the store order. Node layout guessed from the stores (vector at 0x50 and 0x5c, object at 0x2c and 0x44). */
/* Q5 K4 analyser framework: constructor-style initialisers (Top Spin 4, Xbox 360, Swing_DLL.xex). */
typedef unsigned int u32;

/* Swing_DLL.xex 0x881B4590: object finalizer (takes the embedded object address) */
extern void ts4_object_finalize(void *o);
/* Swing_DLL.xex 0x881B4740 / 0x881B47A8: erase [first, last) from a vector (begin, end, cap) */
extern void *ts4_vector_erase_range_881B4740(void *v, void *first, void *last);
extern void *ts4_vector_erase_range_881B47A8(void *v, void *first, void *last);
/* Swing_DLL.xex label lbl_880E3E3C: vtable of the analyser node */
extern char lbl_880E3E3C[];

typedef struct Q5K4Vec { void *first; void *last; void *cap; } Q5K4Vec;

typedef struct Q5K4AnlzNode {
    void *vt;            /* +0x00 */
    u32 f04;             /* +0x04 */
    int f08;             /* +0x08 (-1) */
    int f0c;             /* +0x0c (-1) */
    u32 f10;             /* +0x10 */
    u32 f14;             /* +0x14 */
    u32 f18;             /* +0x18 */
    u32 f1c;             /* +0x1c */
    u32 f20;             /* +0x20 */
    u32 f24;             /* +0x24 */
    u32 p28;             /* +0x28 (not written by the initialiser) */
    u32 o2c[6];          /* +0x2c: embedded object (finalized) */
    u32 f44;             /* +0x44: embedded object (finalized) */
    u32 f48;             /* +0x48 */
    u32 f4c;             /* +0x4c */
    Q5K4Vec v50;         /* +0x50 */
    Q5K4Vec v5c;         /* +0x5c */
} Q5K4AnlzNode;

/* 0x887FC678: zero the node, install the vtable, finalize the two embedded objects, clear both vectors. Returns self. */
Q5K4AnlzNode *ts4_anlz_node_init_887FC678(Q5K4AnlzNode *self)
{
    Q5K4Vec *pv50 = &self->v50;
    Q5K4Vec *pv5c = &self->v5c;
    u32 *pf44 = &self->f44;
    self->f04 = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->f1c = 0;
    self->vt = lbl_880E3E3C;
    self->f20 = 0;
    self->f24 = 0;
    self->f08 = -1;
    self->f0c = -1;
    self->o2c[0] = 0;
    self->o2c[1] = 0;
    self->o2c[2] = 0;
    self->o2c[3] = 0;
    self->o2c[4] = 0;
    self->o2c[5] = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4c = 0;
    self->v50.first = 0;
    self->v50.last = 0;
    self->v50.cap = 0;
    self->v5c.first = 0;
    self->v5c.last = 0;
    self->v5c.cap = 0;
    ts4_object_finalize(self->o2c);
    ts4_object_finalize(pf44);
    ts4_vector_erase_range_881B4740(pv50, pv50->first, pv50->last);
    ts4_vector_erase_range_881B47A8(pv5c, pv5c->first, pv5c->last);
    return self;
}
