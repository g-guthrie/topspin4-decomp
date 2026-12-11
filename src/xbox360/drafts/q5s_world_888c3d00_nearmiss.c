/* nearmiss: 147 off (0x888C3D00 ts4_world_marker_cycle_888C3D00); else-branch matches except the V3 copy load order
 * (x,y,z in target, scheduler gives y,z,x for every local order) and a cur++ register swap; the timer block is a
 * scheduling miss: target loads self->w only after the timer store and addresses the pool through
 * g_ts4_script_constants+0xf70, ours hoists the self->w load and uses __pool@_0+0x420. Tried: per-field locals in
 * all 6 orders, Set(p,x,y,z) args, struct-local copy (lwz/stw, worse), restrict.
 * check: chk.sh <src> ts4_world_marker_cycle_888C3D00=0x888C3D00 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* Swing_DLL.xex (world): ten-marker cycle. While the timer runs, lay the ten markers out along x from the base
 * point and clear their visible flags; afterwards show all but the current marker, advance on a release edge and
 * publish the current position. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldMk_V3 { float x, y, z; } Q5sWorldMk_V3;
typedef struct Q5sWorldMk_Flag { char pad0[4]; u8 on; } Q5sWorldMk_Flag;

typedef struct Q5sWorldMk_World {
    char pad00[0x30];
    Q5sWorldMk_V3 *pos[10];      /* +0x30 */
    Q5sWorldMk_V3 *pos2[10];     /* +0x58 */
    char pad80[0x28];
    Q5sWorldMk_Flag *flag[10];   /* +0xA8 */
    u32 cur;                     /* +0xD0 */
    Q5sWorldMk_V3 *src;          /* +0xD4 */
    char padd8[8];
    u8 *held;                    /* +0xE0 */
    char pade4[0x10];
    int *out;                    /* +0xF4 */
    float *ox;                   /* +0xF8 */
    float *oz;                   /* +0xFC */
    Q5sWorldMk_V3 base;          /* +0x100 */
} Q5sWorldMk_World;

typedef struct Q5sWorldMk_Self {
    char pad00[0x1c];
    u8 enabled;                  /* +0x1C */
    u8 last;                     /* +0x1D */
    char pad1e[2];
    int timer;                   /* +0x20 */
    char pad24[4];
    Q5sWorldMk_World *w;         /* +0x28 */
} Q5sWorldMk_Self;

extern const float lbl_880C8FD0; /* 150.0f */
extern void ts4_if_call_seq_u8_off1c_888C0970(Q5sWorldMk_Self *self);

static __inline void Q5sWorldMk_Set(Q5sWorldMk_V3 *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static __inline void Q5sWorldMk_Place(Q5sWorldMk_Self *self, int i, float dx)
{
    Q5sWorldMk_Set(self->w->pos[i], self->w->base.x + dx, self->w->base.y, self->w->base.z);
    self->w->flag[i]->on = 0;
}

static __inline void Q5sWorldMk_Copy(Q5sWorldMk_Self *self, int i)
{
    Q5sWorldMk_Set(self->w->pos[i], self->w->base.x, self->w->base.y, self->w->base.z);
    self->w->flag[i]->on = 0;
}

static __inline Q5sWorldMk_World *Q5sWorldMk_W(Q5sWorldMk_Self *s) { return s->w; }

static __inline void Q5sWorldMk_Store(int **pp, int v)
{
    **pp = v;
}

static __inline void Q5sWorldMk_Copy3(Q5sWorldMk_V3 *d, const Q5sWorldMk_V3 *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline void Q5sWorldMk_StoreF(float **pp, float v)
{
    **pp = v;
}

/* 0x888C3D00 */
void ts4_world_marker_cycle_888C3D00(Q5sWorldMk_Self *self)
{
    if (!self->enabled) {
        ts4_if_call_seq_u8_off1c_888C0970(self);
        return;
    }
    if (self->timer > 0) {
        self->timer--;
        Q5sWorldMk_Copy(self, 0);
        Q5sWorldMk_Place(self, 1, 50.0f);
        Q5sWorldMk_Place(self, 2, 100.0f);
        Q5sWorldMk_Place(self, 3, lbl_880C8FD0);
        Q5sWorldMk_Place(self, 4, 200.0f);
        Q5sWorldMk_Place(self, 5, 250.0f);
        Q5sWorldMk_Place(self, 6, 300.0f);
        Q5sWorldMk_Place(self, 7, 350.0f);
        Q5sWorldMk_Place(self, 8, 400.0f);
        Q5sWorldMk_Place(self, 9, 450.0f);
    } else {
        int cur = self->w->cur;
        u8 held = *self->w->held;
        int i;
        self->w->flag[cur]->on = held;
        for (i = 0; i < 10; i++) {
            if (cur != i)
                self->w->flag[i]->on = 1;
        }
        if (!held) {
            if (self->last == 1) {
                self->w->flag[cur]->on = 1;
                self->w->cur = self->w->cur == 9 ? 0 : self->w->cur + 1;
                if (self->w->out)
                    Q5sWorldMk_Store(&self->w->out, -1);
            }
            Q5sWorldMk_Copy3(self->w->pos[cur], self->w->src);
        } else {
            if (self->w->out)
                Q5sWorldMk_Store(&self->w->out, 0);
        }
        if (self->w->ox && self->w->oz) {
            Q5sWorldMk_StoreF(&self->w->ox, held ? self->w->pos2[cur]->x : self->w->src->x);
            Q5sWorldMk_StoreF(&self->w->oz, held ? self->w->pos2[cur]->z : self->w->src->z);
        }
        self->last = *self->w->held;
    }
}
