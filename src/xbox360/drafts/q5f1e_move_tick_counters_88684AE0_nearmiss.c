/* nearmiss: 1 instruction off in shape (size 0x208 vs 0x204; perm not run); blocker: ICF-style distinct callees + one hoisted `li r8,0`.
 * 0x88684AE0: per-tick countdown of three counters in self->cfg (+0xC0/+0xC4/+0xC8), posting an event
 * (hash 0xFDBE3EF7 / 0xDCBB46E0 / 0x31217B4C) through 0x88683D78.
 * State:
 * - The target has four separate `bl 0x88683D78`, the first three each followed by their own epilogue. With one
 *   callee name cl 16.00.10224 tail-merges all four calls into one `bl` (size 0x1bc, plain and LTCG /Oc; explicit
 *   returns, an inline wrapper and per-arm inline helpers do not stop it). With four distinct callee names (the
 *   `_b/_c/_d` prototypes below, NOT registered in config/54540859/icf_aliases.json) the block layout and the whole
 *   third arm (+0xF4..end) come out as the target. This is the 0x881A2508 situation (docs/ltcg-route.md section 12):
 *   needs reviewed ICF aliases for 0x88683D78 before it can be checked. Not tested: how few distinct names suffice.
 * - Left after that: in the f_748 == 1 arm the target materializes `li r8,0` (argument d) once, before the
 *   `cfg->f_c8 > 0` test, and decrements in place (`subi r11,r11,1`); this source emits `li r8,0` in each arm
 *   (one instruction more, `subi r8,r11,1`). Tried: `int d = 0` before the test, d read from the known-zero
 *   f_74b (directly and through a local), inline arm helpers taking d.
 * - Proven pieces: `q5f1e_max(0, v)` inline gives the `li 0; subfc; srwi; srwi; subfe; and` clamp; b/c locals read
 *   before the `b == 0` test give `lwz r6; cmpwi; lwz r7` and the propagated `li r6,0`.
 */
struct Q5f1eId { unsigned int hash; };
struct Q5f1eCfg {
    unsigned char pad_00[0x7C];
    int f_7c;      /* +0x7C */
    int f_80;      /* +0x80 */
    float f_84;    /* +0x84 */
    float f_88;    /* +0x88 */
    float f_8c;    /* +0x8C */
    float f_90;    /* +0x90 */
    float f_94;    /* +0x94 */
    unsigned char pad_98[0x28];
    int f_c0;      /* +0xC0 */
    int f_c4;      /* +0xC4 */
    int f_c8;      /* +0xC8 */
};
struct Q5f1eSelf {
    unsigned char pad_00[0x2C];
    struct Q5f1eCfg *cfg;          /* +0x2C */
    unsigned char pad_30[0x718];
    unsigned char f_748, f_749, f_74a, f_74b;
};
struct Q5f1eReg { unsigned char pad[0x27C]; unsigned int f_27c; };
extern struct Q5f1eReg *lbl_88D45B1C;
void ts4_call_seq_u32_off0_88683D78(void *self, struct Q5f1eId id, unsigned int a, unsigned int b,
                                    int c, int d, float f1);
void ts4_call_seq_u32_off0_88683D78_b(void *self, struct Q5f1eId id, unsigned int a, unsigned int b,
                                    int c, int d, float f1);
void ts4_call_seq_u32_off0_88683D78_c(void *self, struct Q5f1eId id, unsigned int a, unsigned int b,
                                    int c, int d, float f1);
void ts4_call_seq_u32_off0_88683D78_d(void *self, struct Q5f1eId id, unsigned int a, unsigned int b,
                                    int c, int d, float f1);

static __inline int q5f1e_max(int a, int b) { return a < b ? b : a; }

void ts4_move_tick_counters_88684AE0(struct Q5f1eSelf *self)
{
    if (self->f_749 == 1 && self->f_74b == 0) {
        if (self->f_748 == 1) {
            struct Q5f1eCfg *t = self->cfg;
            int d = 0;
            if (t->f_c8 > 0) {
                struct Q5f1eId id = {0xFDBE3EF7u};
                t->f_c8--;
                t = self->cfg;
                ts4_call_seq_u32_off0_88683D78(self, id, lbl_88D45B1C->f_27c, 0, 0, d,
                    (float)t->f_c8 * t->f_90 + t->f_8c);
                return;
            } else {
                struct Q5f1eId id = {0xDCBB46E0u};
                self->f_748 = 0;
                t->f_c8 = 0;
                self->cfg->f_c0 = 0;
                self->cfg->f_c4 = 0;
                t = self->cfg;
                ts4_call_seq_u32_off0_88683D78_b(self, id, lbl_88D45B1C->f_27c, t->f_c0, t->f_c4, d, t->f_94);
                return;
            }
        } else {
            struct Q5f1eCfg *t = self->cfg;
            if (t->f_c0 > 0 || t->f_c4 > 0) {
                if (t->f_c4 >= 0) t->f_c4 -= t->f_80;
                if (self->cfg->f_c4 < 0) {
                    int v = self->cfg->f_7c + self->cfg->f_c4;
                    self->cfg->f_c4 = q5f1e_max(0, v);
                    t = self->cfg;
                    if (t->f_c0 > 0) {
                        int b, c, d = 0;
                        t->f_c0--;
                        t = self->cfg;
                        b = t->f_c0;
                        c = t->f_c4;
                        if (b == 0) {
                            struct Q5f1eId id = {0xDCBB46E0u};
                            ts4_call_seq_u32_off0_88683D78_c(self, id, lbl_88D45B1C->f_27c, b, c, d, t->f_94);
                            return;
                        } else {
                            struct Q5f1eId id = {0x31217B4Cu};
                            ts4_call_seq_u32_off0_88683D78_d(self, id, lbl_88D45B1C->f_27c, b, c, d, t->f_88 * (float)b + t->f_84);
                        }
                    }
                }
            }
        }
    }
}
