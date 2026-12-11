/* Swing_DLL.xex (world): for both index groups of the table at +0x220 of the owner's set, copy the two float3 of
 * the current frame's 0x28-byte pose of every listed bone into the bound outputs of the owner's 0x30-byte slots. */
typedef unsigned int u32;

typedef struct Q5sWorldPc_V3 { float x, y, z; } Q5sWorldPc_V3;

typedef struct Q5sWorldPc_Pose {
    char pad00[0xc];
    Q5sWorldPc_V3 a;            /* +0x0C */
    Q5sWorldPc_V3 b;            /* +0x18 */
    char pad24[4];
} Q5sWorldPc_Pose;

typedef struct Q5sWorldPc_Frame {
    char pad00[0xc];
    Q5sWorldPc_Pose *poses;     /* +0x0C */
    char pad10[8];
} Q5sWorldPc_Frame;

typedef struct Q5sWorldPc_Frames { Q5sWorldPc_Frame *items; } Q5sWorldPc_Frames;

typedef struct Q5sWorldPc_Slot {
    char pad00[4];
    Q5sWorldPc_V3 *a;           /* +0x04 */
    Q5sWorldPc_V3 *b;           /* +0x08 */
    u32 count;                  /* +0x0C */
    char pad10[0x20];
} Q5sWorldPc_Slot;

typedef struct Q5sWorldPc_Rel { int off; u32 count; } Q5sWorldPc_Rel;
typedef struct Q5sWorldPc_Group { Q5sWorldPc_Rel ids; char pad08[8]; } Q5sWorldPc_Group;

typedef struct Q5sWorldPc_Set {
    char pad000[0x220];
    Q5sWorldPc_Rel groups;      /* +0x220 self-relative Q5sWorldPc_Group[] */
} Q5sWorldPc_Set;

typedef struct Q5sWorldPc_Owner {
    char pad00[0x20];
    Q5sWorldPc_Frames *frames;  /* +0x20 */
    char pad24[0xc];
    int *frame_ref;             /* +0x30 */
    char pad34[4];
    int frame;                  /* +0x38 */
    char pad3c[0x34];
    Q5sWorldPc_Slot slots[1];   /* +0x70 */
    char pad[0x154 - 0x70 - 0x30];
    Q5sWorldPc_Set *set;        /* +0x154 */
    char pad158[0x18];
    int count;                  /* +0x170 */
} Q5sWorldPc_Owner;

static __inline Q5sWorldPc_Group *Q5sWorldPc_GroupAt(Q5sWorldPc_Rel *r, int g)
{
    return (Q5sWorldPc_Group *)((char *)r + (g * sizeof(Q5sWorldPc_Group) + r->off));
}

static __inline u32 Q5sWorldPc_IdAt(Q5sWorldPc_Rel *r, int i)
{
    return *(u32 *)((char *)r + (i * sizeof(u32) + r->off));
}

static __inline u32 Q5sWorldPc_IdAt2(Q5sWorldPc_Rel *r, int i)
{
    return *(u32 *)((char *)r + (r->off + i * sizeof(u32)));
}

static __inline void Q5sWorldPc_Set3(Q5sWorldPc_V3 *d, const Q5sWorldPc_V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline void Q5sWorldPc_CopyGroup(Q5sWorldPc_Owner *self, Q5sWorldPc_Frame *cur, int g, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        u32 id = Q5sWorldPc_IdAt(&Q5sWorldPc_GroupAt(&self->set->groups, g)->ids, i);
        Q5sWorldPc_Slot *slot = &self->slots[id];
        if (slot->count > 0) {
            Q5sWorldPc_Pose *p = &cur->poses[id];
            Q5sWorldPc_Set3(slot->b, &p->b);
            Q5sWorldPc_Set3(slot->a, &p->a);
        }
    }
}

static __inline void Q5sWorldPc_StoreGroup(Q5sWorldPc_Owner *self, Q5sWorldPc_Frame *cur, int g, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        u32 id = Q5sWorldPc_IdAt2(&Q5sWorldPc_GroupAt(&self->set->groups, g)->ids, i);
        Q5sWorldPc_Slot *slot = &self->slots[id];
        if (slot->count > 0) {
            Q5sWorldPc_Pose *p = &cur->poses[id];
            Q5sWorldPc_Set3(&p->b, slot->b);
            Q5sWorldPc_Set3(&p->a, slot->a);
        }
    }
}

/* 0x888C63E8 */
void ts4_world_pose_copy_888C63E8(Q5sWorldPc_Owner *self)
{
    int op1_pad0 = 0; /* dead locals: operand order of the inlined self-relative adds */
    int op1_pad1 = 0;
    int op1_pad2 = 0;
    Q5sWorldPc_Frame *cur = &self->frames->items[self->frame];
    int n = self->count;
    int g;

    (void)op1_pad0; (void)op1_pad1; (void)op1_pad2;
    for (g = 0; g < 2; g++)
        Q5sWorldPc_CopyGroup(self, cur, g, n);
}

/* 0x888C68F0: the reverse copy, from the slots' outputs into the pose of the frame the owner points at. */
void ts4_world_pose_store_888C68F0(Q5sWorldPc_Owner *self)
{
    int op1_pad0 = 0, op1_pad1 = 0, op1_pad2 = 0, op1_pad3 = 0, op1_pad4 = 0, op1_pad5 = 0, op1_pad6 = 0;
    Q5sWorldPc_Frame *cur = &self->frames->items[*self->frame_ref];
    int n = self->count;
    int g;

    (void)op1_pad0; (void)op1_pad1; (void)op1_pad2; (void)op1_pad3; (void)op1_pad4; (void)op1_pad5; (void)op1_pad6;
    for (g = 0; g < 2; g++)
        Q5sWorldPc_StoreGroup(self, cur, g, n);
}
