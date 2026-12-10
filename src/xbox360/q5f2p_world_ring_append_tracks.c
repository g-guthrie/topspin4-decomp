/* 0x888C6718 (world): append every active track's pending quaternions, packed to 6 bytes each, to the
 * ring buffer (two groups of track ids), advance the write index modulo the capacity, and report 0 after
 * pushing the read index forward when the new data ran over it. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2pRbPacked { unsigned char b[6]; } Q5f2pRbPacked;
typedef struct Q5f2pRbQuat { float v[4]; } Q5f2pRbQuat;
typedef struct Q5f2pRbBuf { char pad00[0xc]; Q5f2pRbPacked *begin; Q5f2pRbPacked *end; } Q5f2pRbBuf;
typedef struct Q5f2pRbSlot { u32 count; char pad04[0x2c]; } Q5f2pRbSlot; /* 0x30 */
typedef struct Q5f2pRbGroup { int ids_rel; char pad04[0xc]; } Q5f2pRbGroup; /* 0x10 */
typedef struct Q5f2pRbDef { char pad00[0x220]; int groups_rel; } Q5f2pRbDef;
typedef struct Q5f2pRbRec { char pad00[0x5c]; int quats_rel; char pad60[0x34]; } Q5f2pRbRec; /* 0x94 */
typedef struct Q5f2pRbSelf {
    char pad00[0x20];
    Q5f2pRbBuf *buf;      /* +0x20 */
    int *recs_rel;        /* +0x24 */
    char pad28[4];
    u32 *rd;              /* +0x2c */
    char pad30[4];
    u32 *wr;              /* +0x34 */
    char pad38[0x24];
    u32 pending;          /* +0x5c */
    char pad60[0x1c];
    Q5f2pRbSlot slots[3]; /* +0x7c */
    char pad10c[0x2f];
    u8 locked;            /* +0x13b */
    char pad13c[0x18];
    Q5f2pRbDef *def;      /* +0x154 */
    char pad158[0x18];
    int count;            /* +0x170 */
} Q5f2pRbSelf;

extern void ts4_quat6_pack_array_881801B8(Q5f2pRbPacked *dst, const Q5f2pRbQuat *src, unsigned int n);

u32 ts4_world_ring_append_tracks_888C6718(Q5f2pRbSelf *self)
{
    Q5f2pRbBuf *buf = self->buf;
    int *recs_rel = self->recs_rel;
    int *recs = (int *)((char *)recs_rel + *recs_rel);
    u32 *wr = self->wr;
    u32 start = *wr;
    int count = self->count;
    u32 cap = (u32)(buf->end - buf->begin);
    u32 ok = 1;
    int j, i;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < count; i++) {
            int *groups = &self->def->groups_rel;
            Q5f2pRbGroup *g = (Q5f2pRbGroup *)((char *)groups + *groups) + j;
            u32 idx = *(u32 *)((char *)g + (g->ids_rel + i * 4));
            u32 n = self->slots[idx].count;
            if (n != 0) {
                u32 w = *self->wr;
                int *rel = &((Q5f2pRbRec *)((char *)recs + *recs) + idx)->quats_rel;
                Q5f2pRbPacked *dst = &buf->begin[w];
                const Q5f2pRbQuat *src = 0;
                if (*rel != -1)
                    src = (const Q5f2pRbQuat *)((char *)rel + *rel);
                if (w + n > cap) {
                    u32 first = cap - w;
                    ts4_quat6_pack_array_881801B8(dst, src, first);
                    ts4_quat6_pack_array_881801B8(buf->begin, src + first, n - first);
                } else {
                    ts4_quat6_pack_array_881801B8(dst, src, n);
                }
                *self->wr = n + *self->wr;
                *self->wr = *self->wr % cap;
            }
        }
    }
    if ((self->locked == 0 && start <= *self->rd && self->pending + start > *self->rd)
        || (self->pending + start >= cap && *self->wr > *self->rd)) {
        *self->rd = (*self->rd + self->pending) % cap;
        ok = 0;
    }
    return ok;
}
