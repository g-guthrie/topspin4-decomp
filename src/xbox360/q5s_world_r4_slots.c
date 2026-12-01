/* World subsystem, round 4 (LTCG route, /Oc): per-pad slot table (0x3c-byte slots at +0x1c, config at +0x204).
 * Check: python3 tools/fn_check_ltcg.py <abs path>/src/xbox360/q5s_world_r4_slots.c
 *        ts4_slot_refresh_active_888C5E10=0x888C5E10 --flags /Oc --auto-context */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5W4Role { char pad[0x1c]; int slot; } Q5W4Role;          /* 0x20-byte role record */
typedef struct Q5W4RelRoles { int off; } Q5W4RelRoles;                    /* self-relative array head */
typedef struct Q5W4SlotCfg {
    char pad[0x44];
    Q5W4RelRoles roles;  /* +0x44 */
    char pad48[0x14];
    u32 mode;            /* +0x5c: hashed mode name */
    char pad60[8];
    u32 variant;         /* +0x68: hashed variant name */
} Q5W4SlotCfg;
typedef struct Q5W4Slot { char pad[0x38]; u8 active; char pad39[3]; } Q5W4Slot;   /* 0x3c bytes */
typedef struct Q5W4SlotHost {
    char pad[0x1c];
    Q5W4Slot slots[8];   /* +0x1c */
    char pad1fc[0x204 - 0x1c - 8 * 0x3c];
    Q5W4SlotCfg *cfg;    /* +0x204 */
} Q5W4SlotHost;

static Q5W4Role *q5w4_role_at(Q5W4RelRoles *r, u32 i)
{
    int o = r->off;
    return (Q5W4Role *)((char *)r + (i * 0x20 + o));
}

/* The inline bool helper gives the target's `cmplwi n,0; beqlr` guard in front of the search loop. */
static int q5w4_roles_have(Q5W4SlotCfg *c, u32 n, int idx)
{
    u32 i;
    for (i = 0; i < n; i++) {
        if (q5w4_role_at(&c->roles, i)->slot == idx)
            return 1;
    }
    return 0;
}

/* Swing_DLL.xex 0x888C5E10: recompute slot idx's active flag: set when one of the first n role records of the
 * config names idx; n is 1 or 4 by config mode, otherwise 2 (4 for one variant). */
void ts4_slot_refresh_active_888C5E10(Q5W4SlotHost *self, int idx)
{
    Q5W4Slot *s = &self->slots[idx];
    Q5W4SlotCfg *cfg;
    u32 n;
    s->active = 0;
    cfg = self->cfg;
    if (cfg->mode == 0xFE32DF8Du)
        n = 1;
    else if (cfg->mode == 0xDD4BF7D9u)
        n = 4;
    else {
        n = 2;
        if (cfg->variant == 0xFB595DB2u)
            n = 4;
    }
    if (q5w4_roles_have(cfg, n, idx))
        s->active = 1;
}
