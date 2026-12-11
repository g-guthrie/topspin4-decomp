/* nearmiss: 22 off with /DW=2 (0x88684700, LTCG /Oc --include ts4_event_alloc_88181240 --include ts4_loop_get_u32_off8_8861DDB0 --context flags(/Ob1):src/xbox360/q5s_cont_r6_event_alloc.cpp src/xbox360/cx11_core_b.c flags(/Ob1):src/xbox360/fk2_004.c src/xbox360/pp1_pool_primer.c); blockers: (1) target keeps addi r11,cfg,0x64 inside the tier loop (first offset read folded as 0x64(cfg), second through r11), we hoist the addi to the pre-header; (2) payload stores: target order name, tier, value, a, b, c; we emit the stfs first for every source order */
/* Move: post the movement-speed event (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sMoveSpd_Tier { u32 name; int level; } Q5sMoveSpd_Tier;
typedef struct Q5sMoveSpd_Tiers { volatile int off; u32 count; } Q5sMoveSpd_Tiers;   /* self-relative array */
typedef struct Q5sMoveSpd_Cfg {
    u8 pad00[0x64];
    Q5sMoveSpd_Tiers tiers;     /* +0x64 */
    u8 pad6c[0xbc - 0x6c];
    float scale;                /* +0xbc */
} Q5sMoveSpd_Cfg;
typedef struct Q5sMoveSpd_Payload {
    u32 name;       /* +0x00 */
    u32 tier;       /* +0x04 */
    int a;          /* +0x08 */
    int b;          /* +0x0c */
    int c;          /* +0x10 */
    float value;    /* +0x14 */
} Q5sMoveSpd_Payload;
typedef struct Q5sMoveSpd_Event { u32 name; u32 size; Q5sMoveSpd_Payload *payload; } Q5sMoveSpd_Event;
typedef struct Q5sMoveSpd_Pair { int first; int second; } Q5sMoveSpd_Pair;
typedef struct Q5sMoveSpd_Self {
    void *queue;                /* +0x00 */
    u8 pad04[0x2c - 4];
    Q5sMoveSpd_Cfg *cfg;        /* +0x2c */
    u8 pad30[0x75c - 0x30];
    u32 hold;                   /* +0x75c */
} Q5sMoveSpd_Self;

extern Q5sMoveSpd_Event *ts4_event_alloc_88181240(void *q, u32 name_hash, Q5sMoveSpd_Pair extra);
extern void ts4_loop_get_u32_off8_8861DDB0(void *queue, Q5sMoveSpd_Event *ev);
void ts4_move_post_speed_event_88684700(Q5sMoveSpd_Self *self, u32 unused, int level, float speed);

static __inline Q5sMoveSpd_Tier *q5s_move_spd_tier(Q5sMoveSpd_Tiers *t, u32 i)
{
#if V == 1
    return &((Q5sMoveSpd_Tier *)((char *)t + t->off))[i];
#elif V == 2
    return (Q5sMoveSpd_Tier *)((char *)t + (i * 8 + t->off));
#elif V == 3
    return (Q5sMoveSpd_Tier *)((char *)t + (t->off + i * 8));
#elif V == 4
    return (Q5sMoveSpd_Tier *)((char *)t + i * 8 + t->off);
#else
    return (Q5sMoveSpd_Tier *)((char *)t + t->off) + i;
#endif
}

static __inline int q5s_move_spd_level(Q5sMoveSpd_Cfg *c, u32 i) { return q5s_move_spd_tier(&c->tiers, i)->level; }
static __inline u32 q5s_move_spd_name(Q5sMoveSpd_Cfg *c, u32 i) { return q5s_move_spd_tier(&c->tiers, i)->name; }
/* 0x88684700 */
void ts4_move_post_speed_event_88684700(Q5sMoveSpd_Self *self, u32 unused, int level, float speed)
{
    Q5sMoveSpd_Cfg *cfg = self->cfg;
    u32 tier = 0xA90612C0;
    u32 i;
    Q5sMoveSpd_Pair extra;
    Q5sMoveSpd_Event *ev;
    Q5sMoveSpd_Payload *p;
    float value;
    (void)unused;
    for (i = 0; i < self->cfg->tiers.count; i++) {
#if W == 5
        if (((Q5sMoveSpd_Tier *)((char *)&cfg->tiers + (i * 8 + cfg->tiers.off)))->level < level) {
            Q5sMoveSpd_Tiers *t = &cfg->tiers;
            tier = *(u32 *)((char *)t + (t->off + i * 8));
#elif W == 6
        if (((Q5sMoveSpd_Tier *)((char *)&cfg->tiers + (i * 8 + cfg->tiers.off)))->level < level) {
            Q5sMoveSpd_Tiers *volatile t = &cfg->tiers;
            tier = q5s_move_spd_tier(t, i)->name;
#elif W == 7
        if (((Q5sMoveSpd_Tier *)((char *)cfg + 0x64 + (i * 8 + cfg->tiers.off)))->level < level) {
            tier = ((Q5sMoveSpd_Tier *)((char *)cfg + 0x64 + (cfg->tiers.off + i * 8)))->name;
#elif W == 1
        Q5sMoveSpd_Tier *t = q5s_move_spd_tier(&cfg->tiers, i);
        if (t->level < level) {
            tier = q5s_move_spd_tier(&cfg->tiers, i)->name;
#elif W == 2
        if (((Q5sMoveSpd_Tier *)((char *)&cfg->tiers + (i * 8 + cfg->tiers.off)))->level < level) {
            tier = q5s_move_spd_tier(&cfg->tiers, i)->name;
#elif W == 3
        Q5sMoveSpd_Tiers *ts = &cfg->tiers;
        if (q5s_move_spd_tier(ts, i)->level < level) {
            tier = q5s_move_spd_tier(ts, i)->name;
#elif W == 4
        if (q5s_move_spd_level(cfg, i) < level) {
            tier = q5s_move_spd_name(cfg, i);
#else
        if (q5s_move_spd_tier(&cfg->tiers, i)->level < level) {
            tier = q5s_move_spd_tier(&cfg->tiers, i)->name;
#endif
            if (tier == 0x1C979B25)
                self->hold = 0x258;
        }
    }
    value = cfg->scale * speed;
    extra.first = 0;
    extra.second = 0;
    ev = ts4_event_alloc_88181240(self->queue, 0xD37D4AF1, extra);
    p = ev->payload;
#if TL == 1
    p->name = 0xD37D4AF1;
    p->tier = tier;
    p->a = -1;
    p->b = -1;
    p->c = -1;
    p->value = value;
#elif TL == 2
    p->name = 0xD37D4AF1;
    p->tier = tier;
    p->a = -1;
    p->value = value;
    p->b = -1;
    p->c = -1;
#elif TL == 3
    p->name = 0xD37D4AF1;
    p->a = -1;
    p->b = -1;
    p->c = -1;
    p->tier = tier;
    p->value = value;
#else
    p->name = 0xD37D4AF1;
    p->tier = tier;
    p->value = value;
    p->a = -1;
    p->b = -1;
    p->c = -1;
#endif
    ts4_loop_get_u32_off8_8861DDB0(self->queue, ev);
}
