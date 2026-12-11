/* nmo33 2026-12-03 nearmiss: 0x887E3F68 (0x138, LTCG /Oc), 25 off with
 *   fn_check_ltcg <this> ts4_lt_tier_887E3F68=fn_887E3F68 --flags /Oc --context "flags(/Ob1):src/xbox360/hs3_g.c"
 * Same family as q5s_nmo33_887E3C18/887E3E50 drafts. Code body is right; every stack offset is 0x20 low:
 * the target has the same dead 0x20 slot at sp+0x50 (key at 0x70, table/buf union at 0x80, frame 0xd0 vs our
 * 0xb0) and the blk->alt lbz is scheduled before the table stores (follows from the frame?).
 * Row select fixed here: `row = 0; if (!b->alt) row = 1;` gives li/bne/li (not cntlzw) -> applies to 887E3E50 too.
 * Table and buf share storage in the target (both at 0x80), so a union (or separate arrays) is fine.
 * Tried for the dead slot: separate arrays (frame 0xb0), table built before the key call (frame 0xd0 but loads
 * hoisted before the call), inline returning a table struct (frame 0xd0, copy stays, 70 off), __declspec(align(16)),
 * unused/dead-store float[8] / char[0x20] locals (all eliminated, no frame change).
 * Idea not tried: an inlined callee with >8 args (outgoing arg area 0x20 above 0x50). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33LtBlk { char pad[0x38]; u8 alt; char p39[0x258 - 0x39]; int level; } Q5sNmo33LtBlk;
typedef struct Q5sNmo33LtCfg { char pad[0x22c]; u32 mode; } Q5sNmo33LtCfg;
typedef struct Q5sNmo33LtObj { char pad[0xa8]; Q5sNmo33LtBlk *blk; char pac[0x104 - 0xac]; Q5sNmo33LtCfg *cfg; } Q5sNmo33LtObj;
extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value[];
extern char lbl_880E5D98[];
extern float ts4_reltbl_get_float_by_key_a8_887CF0A8(Q5sNmo33LtObj *owner, u32 *key);
extern void *ts4_reltbl_find_e34_by_key_887CE950(Q5sNmo33LtObj *owner, u32 *key);
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void fn_887E2C88(Q5sNmo33LtObj *, void *);
int ts4_lt_tier_887E3F68(Q5sNmo33LtObj *self)
{
    u32 key = 0x178CEC28;
    float v = ts4_reltbl_get_float_by_key_a8_887CF0A8(self, &key);
    Q5sNmo33LtBlk *b = self->blk;
    union { float t[2][4]; char buf[0x40]; } u;
    int i;
    int row;
    u.t[1][3] = g_ts4_event_value[0];
    u.t[0][0] = g_ts4_script_constants[0x564 / 4];
    u.t[0][1] = g_ts4_script_constants[0x114 / 4];
    u.t[0][2] = g_ts4_script_constants[0x110 / 4];
    u.t[0][3] = g_ts4_script_constants[0x180 / 4];
    u.t[1][0] = g_ts4_event_value[0x4d0 / 4];
    u.t[1][1] = g_ts4_script_constants[0x698 / 4];
    u.t[1][2] = g_ts4_script_constants[0x180 / 4];
    row = 0;
    if (!b->alt) row = 1;
    for (i = 0; i < 4; i++) {
        if (v < u.t[row][i]) {
            b->level = i + 1;
            ts4_format_text(u.buf, 0x40, lbl_880E5D98, i + 1);
            if (self->cfg->mode != 0xDD4BF7D9u) {
                key = ts4_crc32_cstr_seed_88608590(0, u.buf);
                fn_887E2C88(self, ts4_reltbl_find_e34_by_key_887CE950(self, &key));
            }
            return 1;
        }
    }
    b->level = 1;
    return 1;
}
