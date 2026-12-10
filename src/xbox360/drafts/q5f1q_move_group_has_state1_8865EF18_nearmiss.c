/* nearmiss: 18 off (plain /Oc; perm best 18, 296 candidates); eq tier copy was 32 off. Shape is right
 * (preset result, clrrwi copy of begin via vsize/vat inlines, table pointer local, hoisted off load).
 * Blocker: the target computes the table pointer (addi r10,m,0x70) after the groups load and reuses
 * self's copy register r10; ours emits the addi first into a fresh register, which renumbers the block.
 * Statement order, i/r init position, accessor inlines for the table and re-reading self->mgr: no change.
 * Swing_DLL.xex 0x8865EF18 (move): does any member of the current group have its record in state 1? */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5GRec { char pad[0xc4]; u8 state; char padc5[0x1b]; } Q5GRec;
typedef struct Q5GTable { int off; } Q5GTable;
typedef struct Q5GMember { char pad[0x14]; u32 rec_index; } Q5GMember;
typedef struct Q5GVec { Q5GMember **begin; Q5GMember **end; } Q5GVec;
typedef struct Q5Group { char pad[0x10]; Q5GVec v; } Q5Group;
typedef struct Q5GMgr { char pad[0x70]; Q5GTable table; char pad74[8]; u32 current; } Q5GMgr;
typedef struct Q5GOwner { char pad[0x10]; Q5Group **groups; char pad14[0x1c]; Q5GMgr *mgr; } Q5GOwner;
static __inline int vsize(Q5GVec *v) { return (int)(v->end - v->begin); }
static __inline Q5GMember *vat(Q5GVec *v, int i) { return v->begin[i]; }
static __inline Q5GRec *trec(Q5GTable *t, u32 i) { return &((Q5GRec *)((char *)t + t->off))[i]; }

int ts4_group_has_state1_8865EF18(Q5GOwner *self){ Q5GMgr *m = self->mgr; int r = 0; Q5Group *g = self->groups[m->current]; Q5GTable *t = &m->table; int i; int n = vsize(&g->v);
 for (i = 0; i < n; i++) { if (trec(t, vat(&g->v, i)->rec_index)->state == 1) { r = 1; break; } } return r; }
