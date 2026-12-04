/* nearmiss: 21 off; blocker: register rotation only (state ptr r7 vs target r5, groups base r6 vs r7, row offset r5 vs r6); control flow, loads, stores and scheduling match. Tried declaration orders, pointer/index forms, perm_auto -j1 157 candidates (no gain). Revisit with a shared Ts4 type for the rules state block (self->+8), whose real field/accessor layout may change allocation order. */
/* 0x88669C30: reset the rules state block: clear flags 0x46/0x47/0x68, 0x30 and the 7 bytes at 0x34, set 0x48 = -1, then walk the self-relative group array (0x18-byte rows at +0x24) clearing each row (0xC/0x10) and its self-relative 0xC-byte slot sub-array, and finally clear byte 0x09. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Rel { int off; int count; } Rel;
typedef struct Slot { u32 w0; u32 w4; u8 b8; char pad9[3]; } Slot;
typedef struct Group { Rel slots; u32 w08; u32 w0c; u32 w10; u32 w14; } Group;
typedef struct State {
    char pad00[9]; u8 b09; char pad0a[0x1a];
    Rel groups;          /* +0x24 */
    char pad2c[4];
    u32 w30;             /* +0x30 */
    u8 b34[7];           /* +0x34 */
    char pad3b[0xb];
    u8 b46; u8 b47;      /* +0x46 */
    int w48;             /* +0x48 */
    char pad4c[0x1c];
    u8 b68;              /* +0x68 */
} State;
typedef struct Owner { char pad[8]; State *state; } Owner;

void ts4_rules_state_reset_88669C30(Owner *self)
{
    State *s = self->state;
    int i, j, n;
    Rel *r;
    s->b46 = 0;
    s->w48 = -1;
    s->b47 = 0;
    s->b68 = 0;
    r = &s->groups;
    n = r->count;
    s->w30 = 0;
    s->b34[0] = 0; s->b34[1] = 0; s->b34[2] = 0; s->b34[3] = 0;
    s->b34[4] = 0; s->b34[5] = 0; s->b34[6] = 0;
    for (i = 0; i < n; i++) {
        Group *g = (Group *)((char *)r + r->off) + i;
        int m = g->slots.count;
        g->w0c = 0;
        g->w10 = 0;
        for (j = 0; j < m; j++) {
            ((Slot *)((char *)g + g->slots.off))[j].w0 = 0;
            ((Slot *)((char *)g + g->slots.off))[j].w4 = 0;
            ((Slot *)((char *)g + g->slots.off))[j].b8 = 0;
        }
    }
    s->b09 = 0;
}
