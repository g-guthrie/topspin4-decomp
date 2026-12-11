/* nearmiss: 9 off (size equal, 0x124); first diff +0xF8. Target hoists the actor load (lwz r10,0x74(r11)) above the flag beq in the mode==1 arm and cross-jumps into a shared a4aa store (CB10/CB14). Every source form that shares that store (goto join, nested ternary, local pointer in both arms, switch; 24 variants) hoists the load above the mode test instead (size 0x120); forms that keep it below give 0x134 or this 0x124 with the load after beq. Blocker: MSVC cross-jump/hoist placement, no source lever found. */
/* Base: ts4_pick_swing_id_8866CA00 from src/xbox360/w6a_h.c (head matches bytes 0..0xF4). */
#include "w6a_types.h"
typedef struct W6aCfg5c {
    unsigned char pad00[0x20];
    char *data;                         /* +0x20 */
} W6aCfg5c;

typedef struct W6aNode48 {
    unsigned char pad00[0x5c];
    W6aCfg5c *cfg;                      /* +0x5c */
    unsigned char pad60[0x78 - 0x60];
    int *mode;                          /* +0x78 */
} W6aNode48;

typedef struct W6aActor1068 {
    unsigned char pad00[0x8d0];
    int type;                           /* +0x8d0 */
    unsigned char pad8d4[0x1068 - 0x8d4];
    unsigned int id;                    /* +0x1068 */
} W6aActor1068;

typedef struct W6aMode4c {
    unsigned char pad00[0x2c];
    int kind;                           /* +0x2c */
    unsigned char pad30[0x74 - 0x30];
    W6aActor1068 *actor;                /* +0x74 */
} W6aMode4c;

typedef struct W6aHost1c {
    unsigned char pad00[0x48];
    W6aNode48 *node;                    /* +0x48 */
    W6aMode4c *mode;                    /* +0x4c */
    unsigned char pad50[0x74 - 0x50];
    W6aActor1068 *actor;                /* +0x74 */
} W6aHost1c;

typedef struct W6aSelf1c {
    unsigned char pad00[0x1c];
    W6aHost1c *host;                    /* +0x1c */
} W6aSelf1c;

extern const float g_ts4_event_value;
#define HEAD Vx1Vec t; int flag; \
    t.v = *(__vector4 *)(self->host->node->cfg->data + 0x40); \
    if (self->host->actor->type == (int)0xa2eda1e7u) { \
        vx1_vec_set_x(&t, -vx1_vec_x(&t)); \
        vx1_vec_set_z(&t, -vx1_vec_z(&t)); \
    } \
    flag = vx1_vec_x(&t) < g_ts4_event_value;
void ts4_pick_swing_id_8866CA00(W6aSelf1c *self) { HEAD
    if (self->host->mode->kind == 2) self->host->actor->id = !(unsigned char)flag ? 0xa4aac6d8u : 0xbf5d35b1u;
    else if (*self->host->node->mode == 1 && (unsigned char)flag) self->host->actor->id = 0xd32429a6u;
    else self->host->actor->id = 0xa4aac6d8u; }
