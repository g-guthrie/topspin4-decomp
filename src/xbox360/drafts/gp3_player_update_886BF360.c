/* Swing_DLL 0x886BF360. PlayerController update. Offsets use 32-bit pointers.
 * Slot flags are in the relative table at match+0x44, not the swing command. */
typedef unsigned char Byte;
typedef unsigned int Hash;

typedef struct PlayerCtx PlayerCtx;
typedef struct {
    Byte pad[0x5d9];
    Byte volley;
    Byte pad2[0x6f1 - 0x5da];
    Byte release_pending;
    Byte pad3[0xbc8 - 0x6f2];
    int swing_id;
    Byte pad4[0xfba - 0xbcc];
    Byte partner_flag;
} SwingState;
typedef struct { Byte pad[0x329]; Byte flag329; } Phase;
typedef struct { Byte pad[0x6c]; Hash kind; } Situation;
typedef struct { Byte pad[4]; int skip_rel; Byte pad2[0x104 - 8]; int slots_rel; } Info;
typedef struct {
    Byte pad[0x30];
    Phase *phase;
    Byte pad2[0x40 - 0x34];
    Situation *situation;
    Info *info;
} MatchCtx;
typedef struct { Byte pad[0x10]; PlayerCtx **players; Byte pad2[0x2c - 0x14]; int mode; } Team;
typedef struct { Byte pad[0xd2]; Byte signal, miss; } Instance;
typedef struct { Byte pad[0x14]; Byte playing; } ClipStatus;
struct PlayerCtx {
    Byte pad[0x10];
    Byte human;
    Byte pad2[3];
    int slot, team_index;
    Byte pad3[0x48 - 0x1c];
    MatchCtx *match;
    Team *team;
    Byte pad4[8];
    void *sub;
    Byte pad5[0x74 - 0x5c];
    SwingState *state;
    Byte pad6[8];
    Instance *instance;
    ClipStatus *clip;
    Byte pad7[0x94 - 0x88];
    Byte registry[0x3bc - 0x94];
    int field3bc;
};
typedef struct {
    Byte pad[0x1c];
    PlayerCtx *owner;
    Byte pad2[0x58d - 0x20];
    Byte latched;
    Byte pad3[0x59f - 0x58e];
    Byte signalled;
} Controller;

void ga3_update_sub_controller_8867DEF0(void *sub);
void fn_8867DF68(void *sub);
void ts4_player_update_stat_curves_8869D720(PlayerCtx *p);
void fn_886BF260(Controller *c);
void ts4_select_approach_hash_886782D0(Controller *c);
Byte fn_8826ACB8(void *registry, const Hash *key);

static __inline Byte *slot_flag(PlayerCtx *p)
{
    int *base = &p->match->info->slots_rel;
    return (Byte *)base + *base + p->slot * 0x140 + 0xd0;
}

static __inline PlayerCtx *other_player(Team *team, PlayerCtx *p)
{
    if (*(volatile int *)&team->mode == 2)
        return team->players[p->team_index == 0];
    return p;
}

void fn_886BF360(Controller *c)
{
    PlayerCtx *p, *partner;
    void *sub;
    Hash key;
    Byte ready;
    if (!c->signalled && !c->owner->state->release_pending && *slot_flag(c->owner)) {
        c->signalled = 1;
        c->owner->instance->signal = 1;
    }

    p = c->owner;
    if (p->human || !p->match->phase->flag329 || p->match->situation->kind != 0xa6a1b2aeu) {
        sub = p->sub;
        ga3_update_sub_controller_8867DEF0(sub);
        fn_8867DF68(sub);
        p = c->owner;
        if (p->human) {
            int *base = &p->match->info->skip_rel;
            if (!*((Byte *)base + *base + p->slot))
                ts4_player_update_stat_curves_8869D720(p);
        }
        fn_886BF260(c);
        ts4_select_approach_hash_886782D0(c);
    }

    p = c->owner;
    if (p->team->mode == 2) {
        partner = other_player(p->team, p);
        key = 0xc4ceeec0u; /* Receiver */
        if (p->human && !partner->human && c->latched &&
            fn_8826ACB8(partner->registry, &key) && !partner->clip->playing && p->field3bc < 0)
            partner->state->partner_flag = 1;
    }

    p = c->owner;
    key = 0x470600f5u; /* Aiming */
    ready = p->state->swing_id != -1 && !p->state->volley && fn_8826ACB8(p->registry, &key);
    *slot_flag(p) = ready;
}
