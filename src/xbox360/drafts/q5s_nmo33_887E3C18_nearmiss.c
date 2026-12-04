/* nmo33 2026-12-03 nearmiss: 0x887E3C18 (0xf8, LTCG /Oc), 16 off with
 *   fn_check_ltcg src/xbox360/drafts/q5s_nmo33_887E3C18_nearmiss.c ts4_lv_level_887E3C18=0x887E3C18 --flags /Oc \
 *     --context "flags(/Ob1):src/xbox360/hs3_g.c"
 * Behaviour: v = reltbl float for key 0x178CEC28; thresholds t[6] = {0.0, c[0x29c], 0.5, c[0x8fc], c[0x110],
 * c[0x180]}; for i = 1..5, when !(t[i-1] > v) && v < t[i]: blk(+0xa8)->level(+0x264) = i, format "%d"-style
 * text (lbl_880E5E8C) into buf[0x40], crc it and pass the found e34 to fn_887E2C88. Returns 1.
 * Blockers: (1) frame 0xf0 vs 0xd0: the target has a dead 0x20 slot at sp+0x50 below key (0x70); t is at
 * 0x80 and buf at 0xa0. Sibling 0x887E3E50 has the same layout. (2) The literal 0.0 lives at -0x4d0 from the
 * 0.5 pool entry (lbl_8814B910); our pool puts it at +4 (1 instruction, whole-program pool layout).
 * Tried: extern lbl_8814B910[-0x4d0/4] / g_ts4_event_value forms (right offsets, wrong float registers, 20/16 off);
 * literals with t[2] = 0.5f assigned first (registers right; this file); unused char[0x20], key2, key[8] (frame
 * 0xe0), a struct-copied table (frame right, but the copy loop stays, 54), C++ ctor or inline returning the table
 * (16), aggregate initialiser, t[8]/t[12]/buf[0x60] sizes. */
typedef unsigned int u32;
typedef struct Q5sNmo33LwBlk { char pad[0x264]; int level; } Q5sNmo33LwBlk;
typedef struct Q5sNmo33LwObj { char pad[0xa8]; Q5sNmo33LwBlk *blk; } Q5sNmo33LwObj;
extern const float g_ts4_script_constants[];
extern const float lbl_8814B910[];
extern char lbl_880E5E8C[];
extern float ts4_reltbl_get_float_by_key_a8_887CF0A8(Q5sNmo33LwObj *owner, u32 *key);
extern void *ts4_reltbl_find_e34_by_key_887CE950(Q5sNmo33LwObj *owner, u32 *key);
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void fn_887E2C88(Q5sNmo33LwObj *, void *);
int ts4_lv_level_887E3C18(Q5sNmo33LwObj *self)
{
    u32 key = 0x178CEC28;
    float v = ts4_reltbl_get_float_by_key_a8_887CF0A8(self, &key);
    float t[6];
    char buf[0x40];
    int i;
    t[2] = 0.5f;
    t[0] = 0.0f;
    t[1] = g_ts4_script_constants[0x29c / 4];
    t[3] = g_ts4_script_constants[0x8fc / 4];
    t[4] = g_ts4_script_constants[0x110 / 4];
    t[5] = g_ts4_script_constants[0x180 / 4];
    for (i = 1; i < 6; i++) {
        if (!(t[i - 1] > v) && v < t[i]) {
            self->blk->level = i;
            ts4_format_text(buf, 0x40, lbl_880E5E8C, i);
            key = ts4_crc32_cstr_seed_88608590(0, buf);
            fn_887E2C88(self, ts4_reltbl_find_e34_by_key_887CE950(self, &key));
            break;
        }
    }
    return 1;
}
