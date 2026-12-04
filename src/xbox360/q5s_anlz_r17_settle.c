/* q5s anlz 0x887F76D0: settle loop. With +0x41 set, repeat passes over the group vector (+0x34/+0x38, count taken
 * once) until no node reports a change: per group, call update (slot 3) then commit (slot 4) on each node of +0x30,
 * bump the pass counter at +0x28->+4, then call update on each node of +0x3C (result ignored).
 * Plain route, /Oc. Codegen: the group count read through a `first` local gives the `lwzx rX, off, base` order of the
 * per-group load; `self->groups_last - self->groups_first` swaps the lwzx operands. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sAnlzSettleNode Q5sAnlzSettleNode;
typedef struct Q5sAnlzSettleNodeVt {
    void *s[3];
    u8 (*update)(Q5sAnlzSettleNode *self);   /* +0x0C */
    void (*commit)(Q5sAnlzSettleNode *self); /* +0x10 */
} Q5sAnlzSettleNodeVt;
struct Q5sAnlzSettleNode { Q5sAnlzSettleNodeVt *vt; };
typedef struct Q5sAnlzSettleCounter { u32 pad; int passes; } Q5sAnlzSettleCounter;
typedef struct Q5sAnlzSettleGroup {
    u8 pad00[0x28];
    Q5sAnlzSettleCounter *counter;     /* +0x28 */
    u8 pad2c[4];
    Q5sAnlzSettleNode **nodes_first;   /* +0x30 */
    Q5sAnlzSettleNode **nodes_last;    /* +0x34 */
    u8 pad38[4];
    Q5sAnlzSettleNode **posts_first;   /* +0x3C */
    Q5sAnlzSettleNode **posts_last;    /* +0x40 */
} Q5sAnlzSettleGroup;
typedef struct Q5sAnlzSettleOwner {
    u8 pad00[0x34];
    Q5sAnlzSettleGroup **groups_first; /* +0x34 */
    Q5sAnlzSettleGroup **groups_last;  /* +0x38 */
    u8 pad3c[5];
    u8 settling;                       /* +0x41 */
} Q5sAnlzSettleOwner;

void ts4_anlz_settle_887F76D0(Q5sAnlzSettleOwner *self)
{
    u32 n, i;
    u8 changed;
    Q5sAnlzSettleGroup **first;
    self->settling = 1;
    first = self->groups_first;
    n = self->groups_last - first;
    do {
        changed = 0;
        for (i = 0; i < n; i++) {
            Q5sAnlzSettleGroup *g = self->groups_first[i];
            u8 any = 0;
            u32 m = g->nodes_last - g->nodes_first, j;
            for (j = 0; j < m; j++) {
                any = g->nodes_first[j]->vt->update(g->nodes_first[j]) || any;
                g->nodes_first[j]->vt->commit(g->nodes_first[j]);
            }
            g->counter->passes++;
            m = g->posts_last - g->posts_first;
            for (j = 0; j < m; j++)
                g->posts_first[j]->vt->update(g->posts_first[j]);
            changed = any || changed;
        }
    } while (changed == 1);
    self->settling = 0;
}
