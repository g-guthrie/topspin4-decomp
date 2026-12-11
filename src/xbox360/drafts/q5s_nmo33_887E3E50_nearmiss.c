/* nmo33 2026-12-03 nearmiss: 0x887E3E50 (0x114, LTCG /Oc), 61 off (first form only) with
 *   --context "flags(/Ob1):src/xbox360/hs3_g.c" (needed: the target reads self->+0xa8 through r3 after the
 *   float call). Same 0xf0 frame mystery as q5s_nmo33_887E3C18_nearmiss.c (dead 0x20 slot at sp+0x50).
 * Behaviour: v = reltbl float (key 0x178CEC28); t[2][3] = {{0.5, lbl_880D0938, c[0x180]}, {0.5, c[0x180], 0.0}};
 * row = blk->+0x38 == 0 (target: li 0 / branch / li 1, not cntlzw); first j < 3 with v < t[row][j]:
 * blk->+0x25c = j + 1, format lbl_880E5E0C with j, crc, find e34, fn_887E2C88; else blk->+0x25c = 1. Returns 1.
 * Only one form tried; the row select and the frame are open. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33SlBlk { char pad[0x38]; u8 alt; char pad39[0x25c - 0x39]; int level; } Q5sNmo33SlBlk;
typedef struct Q5sNmo33SlObj { char pad[0xa8]; Q5sNmo33SlBlk *blk; } Q5sNmo33SlObj;
extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value[];
extern const float lbl_880D0938;
extern char lbl_880E5E0C[];
extern float ts4_reltbl_get_float_by_key_a8_887CF0A8(Q5sNmo33SlObj *owner, u32 *key);
extern void *ts4_reltbl_find_e34_by_key_887CE950(Q5sNmo33SlObj *owner, u32 *key);
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void fn_887E2C88(Q5sNmo33SlObj *, void *);
int ts4_sl_level_887E3E50(Q5sNmo33SlObj *self)
{
    u32 key = 0x178CEC28;
    float v = ts4_reltbl_get_float_by_key_a8_887CF0A8(self, &key);
    Q5sNmo33SlBlk *blk = self->blk;
    float t[2][3];
    char buf[0x40];
    int row, j;
    t[1][2] = g_ts4_event_value[0];
    t[0][0] = g_ts4_event_value[0x4d0 / 4];
    t[0][1] = lbl_880D0938;
    t[0][2] = g_ts4_script_constants[0x180 / 4];
    t[1][0] = g_ts4_event_value[0x4d0 / 4];
    t[1][1] = g_ts4_script_constants[0x180 / 4];
    row = blk->alt == 0;
    for (j = 0; j < 3; j++) {
        if (v < t[row][j]) {
            blk->level = j + 1;
            ts4_format_text(buf, 0x40, lbl_880E5E0C, j);
            key = ts4_crc32_cstr_seed_88608590(0, buf);
            fn_887E2C88(self, ts4_reltbl_find_e34_by_key_887CE950(self, &key));
            return 1;
        }
    }
    blk->level = 1;
    return 1;
}
