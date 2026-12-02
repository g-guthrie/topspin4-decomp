/* nearmiss: 24 off; LTCG route, context pp1_pool_primer.c. Second id of each block: the target builds it in the
 * same stack slot as the first (0x58) and copies only words 0/1 back into that slot while passing the third in a
 * register; a separate local `t` gives that copy shape but in its own slot (frame 0xb0 vs 0xa0), `id = *make(&id)`
 * also stores word 2, and a by-value (sret) make reorders everything. Probably a C++ by-value id class. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sPubSlotInitId { u32 a; u32 b; u32 c; } Q5sPubSlotInitId;
typedef struct Q5sPubSlotInitSlot {
    u32 h0;                 /* +0x00 */
    float f4;               /* +0x04 */
    u8 pad08[0x38];
    int f40;                /* +0x40 */
    u32 pad44;
    int f48;                /* +0x48 */
    u8 pad4c[8];
    u32 h54;                /* +0x54 */
    u8 pad58[0x110];
    float f168;             /* +0x168 */
} Q5sPubSlotInitSlot;
typedef struct Q5sPubSlotInitSelf {
    u8 pad00[0x2d];
    u8 first;               /* +0x2D */
    u8 second;              /* +0x2E */
} Q5sPubSlotInitSelf;

extern float g_ts4_script_constants[];
extern char lbl_880D76F8[], lbl_880D770C[], lbl_880D7728[], lbl_880D7740[];
Q5sPubSlotInitSlot *ts4_loop_get_u32_off28_888D8730(Q5sPubSlotInitSelf *self, const u32 *key);
Q5sPubSlotInitId *ts4_if_set_u32_off0_8862C0E8(Q5sPubSlotInitId *out, const char *name);
u32 ts4_glue_handle_resolve_88923530(u32 c, Q5sPubSlotInitId id, u32 key);

void ts4_pub_slots_init_888E7DE0(Q5sPubSlotInitSelf *self)
{
    float one = g_ts4_script_constants[0];
    if (self->first) {
        u32 key = 0x3E27A012;
        Q5sPubSlotInitSlot *s = ts4_loop_get_u32_off28_888D8730(self, &key);
        if (s) {
            Q5sPubSlotInitId id;
            ts4_if_set_u32_off0_8862C0E8(&id, lbl_880D76F8);
            s->h54 = ts4_glue_handle_resolve_88923530(id.c, id, 0x01E22D37);
            { Q5sPubSlotInitId t = *ts4_if_set_u32_off0_8862C0E8(&id, lbl_880D770C);
              s->h0 = ts4_glue_handle_resolve_88923530(t.c, t, 0x0F7236DD); }
            s->f4 = one;
            s->f168 = one;
            s->f40 = 1;
            s->f48 = 0;
        }
    }
    if (self->second) {
        u32 key = 0x3E27A012;
        Q5sPubSlotInitSlot *s = ts4_loop_get_u32_off28_888D8730(self, &key);
        if (s) {
            Q5sPubSlotInitId id;
            ts4_if_set_u32_off0_8862C0E8(&id, lbl_880D7728);
            s->h54 = ts4_glue_handle_resolve_88923530(id.c, id, 0x01E22D37);
            { Q5sPubSlotInitId t = *ts4_if_set_u32_off0_8862C0E8(&id, lbl_880D7740);
              s->h0 = ts4_glue_handle_resolve_88923530(t.c, t, 0x0F7236DD); }
            s->f4 = one;
            s->f168 = one;
            s->f40 = 1;
            s->f48 = 0;
        }
    }
}
