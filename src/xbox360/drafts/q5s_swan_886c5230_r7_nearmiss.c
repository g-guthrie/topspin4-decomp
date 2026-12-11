/* nmo 2026-12-02: an address-taken offset in rel_ptr (`int o; int *po = &o; *po = r->off;`) does give the target `add r10,base,off`, but the add is no longer CSEd above the bne (sunk into each branch, 0xc8). Hoisting it into a named p (plain, address-taken, or via an rpa() helper), or merging the two calls into one, breaks the shape (44 off). Mixed helper spellings, `(char*)r + r->off` at the first level and `r->off + (char*)r` nested (the target's else-branch shows off-first at 0x886C52C4), stay 1 off. */
/* nearmiss: 1 off (LTCG /Oc and plain); concrete blocker: add operand order at 0x886C5260 (target add r10,base,off for the
 * rec+0x5C payload pointer CSEd across both branches; ours add r10,off,base). Insensitive to helper spelling (8 forms), C++ member,
 * branch swap; dead-local pads 0-12 (pad 5 flips the tail adds instead); a named base local or a payload helper with a local
 * breaks the shape (41+ off); perm_auto --targeted 300 s: no gain. Rest of the body is byte-exact. */
/*
 * Top Spin 4 (Swing_DLL.xex): clip record -> channel row lookup (q5s round 7, subsystem swan).
 * LTCG route (fn_check_ltcg.py, /Oc, pool primer context).
 */

/* Self-relative offset: target = (char *)this + off. */
typedef struct Ts4SwanRel {
    int off;                                     /* +0x00 */
} Ts4SwanRel;

typedef struct Ts4SwanClipHead {
    char pad_00[0xC];
    short row;                                   /* +0x0C */
} Ts4SwanClipHead;

/* 0x1C-byte row descriptor; first halfword is the channel index. */
typedef struct Ts4SwanRowDesc {
    short channel;                               /* +0x00 */
    char pad_02[0x1A];
} Ts4SwanRowDesc;

typedef struct Ts4SwanClipDb {
    char pad_00[0x60];
    Ts4SwanRel rows;                             /* +0x60 Ts4SwanRowDesc[] */
    char pad_64[0x8];
    Ts4SwanRel channels;                         /* +0x6C 16-byte records */
} Ts4SwanClipDb;

typedef struct Ts4SwanClipOwner {
    char pad_00[0xC];
    Ts4SwanClipDb *db;                           /* +0x0C */
} Ts4SwanClipOwner;

typedef struct Ts4SwanClipMgr {
    char pad_00[0x48];
    Ts4SwanClipOwner *owner;                     /* +0x48 */
} Ts4SwanClipMgr;

typedef struct Ts4SwanClipRec {
    char pad_00[0x5C];
    Ts4SwanRel data;                             /* +0x5C */
    unsigned int kind;                           /* +0x60 */
} Ts4SwanClipRec;

static __inline char *ts4_swan_rel_ptr(Ts4SwanRel *r) { return r->off + (char *)r; }
static __inline char *ts4_swan_rel_at(Ts4SwanRel *r, int byte_off) { return (char *)r + (byte_off + r->off); }
static __inline void *ts4_swan_clip_db_channel(Ts4SwanClipDb *db, Ts4SwanClipHead *clip)
{
    short ch = ((Ts4SwanRowDesc *)ts4_swan_rel_at(&db->rows, clip->row * 0x1C))->channel;
    return ts4_swan_rel_at(&db->channels, ch * 16);
}

/* 0x886C5230: channel record for clip rec (direct clip when kind 0xA0B2A282, else entry key of a clip set). */
void *ts4_swan_clip_channel_886C5230(Ts4SwanClipMgr *self, Ts4SwanClipRec *rec, unsigned int key)
{
    void *r = 0;
    if (rec != 0) {
        if (rec->kind == 0xA0B2A282u)
            r = ts4_swan_clip_db_channel(self->owner->db, (Ts4SwanClipHead *)ts4_swan_rel_ptr(&rec->data));
        else
            r = ts4_swan_clip_db_channel(self->owner->db, (Ts4SwanClipHead *)ts4_swan_rel_ptr((Ts4SwanRel *)ts4_swan_rel_at((Ts4SwanRel *)ts4_swan_rel_ptr(&rec->data), key * 8)));
    }
    return r;
}
