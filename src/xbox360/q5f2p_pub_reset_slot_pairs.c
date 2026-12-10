/* 0x888F09E0 (pub): mark the owner state 0x03B99CE2; when the owner mode is 0x95CC4483 roll the upset,
 * else reset every item's slot pair on service 0x9C70EAF3; then raise the dirty byte. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2pSpItem { char pad00[0x30]; u32 id; char pad34[0x10]; } Q5f2pSpItem; /* 0x44 */
typedef struct Q5f2pSpVec { Q5f2pSpItem *first; Q5f2pSpItem *last; } Q5f2pSpVec;
typedef struct Q5f2pSpFlags { char pad00[0x5d]; u8 dirty; } Q5f2pSpFlags;
typedef struct Q5f2pSpOwner { char pad00[0x18]; u32 state; char pad1c[0xc]; u32 mode; } Q5f2pSpOwner;
typedef struct Q5f2pSpSelf {
    char pad00[0x20];
    Q5f2pSpFlags *flags;  /* +0x20 */
    Q5f2pSpOwner *owner;  /* +0x24 */
    char pad28[4];
    Q5f2pSpVec items;     /* +0x2c */
} Q5f2pSpSelf;

extern void ts4_pub_roll_upset_888E3D78(Q5f2pSpSelf *self);
extern char *ts4_find_service(u32 id);
extern u32 ts4_set_slot_pair_888F0650(char *self, u32 idx, int a, int b, u32 c);

static __inline int q5f2p_sp_size(const Q5f2pSpVec *v) { return (int)(v->last - v->first); }
static __inline Q5f2pSpItem *q5f2p_sp_at(const Q5f2pSpVec *v, int i) { return &v->first[i]; }

void ts4_pub_reset_slot_pairs_888F09E0(Q5f2pSpSelf *self)
{
    char *svc;
    self->owner->state = 0x03B99CE2u;
    if (self->owner->mode == 0x95CC4483u) {
        ts4_pub_roll_upset_888E3D78(self);
        return;
    }
    svc = ts4_find_service(0x9C70EAF3u);
    if (svc != 0) {
        int i;
        for (i = 0; i < q5f2p_sp_size(&self->items); i++)
            ts4_set_slot_pair_888F0650(svc, q5f2p_sp_at(&self->items, i)->id, 2, 2, 0);
    }
    self->flags->dirty = 1;
}
