/* Swing_DLL.xex (swan): start a free 0x80-byte playback slot of the owner's slot table for a clip request. */
#include "vx1_vector.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Q5sSwanSs_Handle { u32 a, b, c; } Q5sSwanSs_Handle;

typedef struct Q5sSwanSs_Slot {
    __vector4 pos;          /* +0x00 */
    char pad10[0x10];
    float f20, f24, f28, f2c; /* +0x20 */
    char pad30[0x14];
    u32 state;              /* +0x44 0 = free */
    u32 value;              /* +0x48 */
    char pad4c[4];
    float f50;              /* +0x50 */
    u32 f54;                /* +0x54 */
    u32 f58;                /* +0x58 */
    char pad5c[0xc];
    u32 f68;                /* +0x68 */
    char pad6c[4];
    u8 b70, b71, b72, b73, b74, b75, b76; /* +0x70 */
    char pad77[9];
} Q5sSwanSs_Slot;

typedef struct Q5sSwanSs_Rel { int off; u32 count; } Q5sSwanSs_Rel;

static __inline Q5sSwanSs_Slot *Q5sSwanSs_Begin(Q5sSwanSs_Rel *r)
{
    Q5sSwanSs_Slot *b = 0;
    if (r->off != -1)
        b = (Q5sSwanSs_Slot *)((char *)r + r->off);
    return b;
}

static __inline Q5sSwanSs_Slot *Q5sSwanSs_End(Q5sSwanSs_Rel *r)
{
    Q5sSwanSs_Slot *e = 0;
    if (r->off != -1)
        e = (Q5sSwanSs_Slot *)((char *)r + r->off) + r->count;
    return e;
}

typedef struct Q5sSwanSs_Table {
    char pad000[0x14c];
    u8 b14c;                /* +0x14C */
    char pad14d[0x250 - 0x14d];
    __vector4 origin;       /* +0x250 */
    char pad260[0x49c - 0x260];
    Q5sSwanSs_Rel slots;    /* +0x49C self-relative {offset, count}, offset -1 = none */
} Q5sSwanSs_Table;

typedef struct Q5sSwanSs_Flags { char pad[0x1c]; u8 b1c, b1d; } Q5sSwanSs_Flags;
typedef struct Q5sSwanSs_Cfg { char pad[0x34]; Q5sSwanSs_Flags *flags; } Q5sSwanSs_Cfg;

typedef struct Q5sSwanSs_Rig {
    char pad00[0x10];
    Q5sSwanSs_Cfg *cfg;     /* +0x10 */
    Q5sSwanSs_Table *table; /* +0x14 */
    char pad18[0x548 - 0x18];
    Q5sSwanSs_Handle res;   /* +0x548 */
} Q5sSwanSs_Rig;

typedef struct Q5sSwanSs_Pending { char pad[0x110]; u8 pending; } Q5sSwanSs_Pending;

typedef struct Q5sSwanSs_Owner {
    char pad00[0x1c];
    Q5sSwanSs_Rig *rig;     /* +0x1C */
    Q5sSwanSs_Pending *pend; /* +0x20 */
    Q5sSwanSs_Slot *current; /* +0x24 */
    char pad28[9];
    u8 busy;                /* +0x31 */
} Q5sSwanSs_Owner;

typedef struct Q5sSwanSs_Kind { char pad[4]; u32 hash; } Q5sSwanSs_Kind;
typedef struct Q5sSwanSs_Clip { char pad[0xc]; u16 id; } Q5sSwanSs_Clip;
typedef struct Q5sSwanSs_Desc { char pad[4]; Q5sSwanSs_Kind *kind; Q5sSwanSs_Clip *clip; } Q5sSwanSs_Desc;
typedef struct Q5sSwanSs_Src { char pad[0x78]; u32 f78; } Q5sSwanSs_Src;

typedef struct Q5sSwanSs_Req {
    char pad00[4];
    Q5sSwanSs_Desc *desc;   /* +0x04 */
    char pad08[4];
    float f0c, f10, f14, f18; /* +0x0C */
    char pad1c[0x18];
    Q5sSwanSs_Src *src;     /* +0x34 */
    char pad38[4];
    float f3c;              /* +0x3C */
    char pad40[0x38];
    u32 f78;                /* +0x78 */
    Q5sSwanSs_Slot *slot;   /* +0x7C */
} Q5sSwanSs_Req;

typedef struct Q5sSwanSs_Res { char pad[0x1030]; u8 dirty; } Q5sSwanSs_Res;

extern Q5sSwanSs_Res *ts4_glue_handle_resolve_88923530(u32 pool, Q5sSwanSs_Handle h, u32 hash);

static __inline u8 Q5sSwanSs_Enabled(Q5sSwanSs_Flags *f) { return f->b1c && !f->b1d; }

/* 0x886CC120 */
void ts4_swan_slot_start_886CC120(Q5sSwanSs_Owner *self, Q5sSwanSs_Req *req, u32 value)
{
    Q5sSwanSs_Rig *rig = self->rig;
    Q5sSwanSs_Slot *found;
    Q5sSwanSs_Slot *it;
    Q5sSwanSs_Slot *end;
    Q5sSwanSs_Table *t;

    if (!Q5sSwanSs_Enabled(rig->cfg->flags))
        return;
    if (self->busy)
        return;
    t = rig->table;
    found = 0;
    it = Q5sSwanSs_Begin(&t->slots);
    end = Q5sSwanSs_End(&t->slots);
    for (; it != end; it++) {
        if (it->state == 0) {
            found = it;
            it->state = 0x7E63F4;
            if (req->src)
                it->f54 = req->src->f78;
            else
                it->f54 = 0;
            it->f58 = req->f78;
            it->value = value;
            it->b75 = 0;
            it->f20 = req->f0c;
            it->f24 = req->f10;
            it->f28 = req->f14;
            it->f2c = req->f18;
            it->f68 = 0;
            it->f50 = req->f3c;
            it->b71 = 0;
            it->b70 = 0;
            it->b72 = 0;
            it->b73 = self->rig->table->b14c;
            req->slot = it;
            it->b76 = self->pend->pending;
            if (it->b76) {
                Q5sSwanSs_Handle h = self->rig->res;
                ts4_glue_handle_resolve_88923530(h.c, h, 0x25FCD125u)->dirty = 1;
                self->pend->pending = 0;
            }
            if (req->desc->kind->hash == 0x2DB2D90Fu) {
                it->b74 = 1;
                it->pos = self->rig->table->origin;
            } else {
                it->b74 = 0;
            }
            break;
        }
    }
    if (req->desc->clip->id != 0xFFFF)
        self->current = found;
}
