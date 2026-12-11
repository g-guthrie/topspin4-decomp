/* nearmiss: about 4 real off, 1 instruction short (0x19c vs 0x1a0; raw count 94 is shift noise); perm not run.
 * LTCG /Oc, context: flags(/Ob1):w7a_g.c, flags(/Ob1):ga1_gameplay_a.c, w5c_a.c (supplies the module's named
 * zero so the literal 0.0f selects become mfcr/lfsx table selects and the zero stays in f31), pp1_pool_primer.c;
 * --include ts4_push_tagged_element_88648020.
 * Got right: both table selects, zero held in f31, compare-before-call with the shared plain push, the
 * `mr r9,r11` copy and second centre load (compare through r, both arms through self->cur).
 * Left: (1) the target has a dead `clrlwi r9,r9,24` of the frozen byte after the test (frozen in r9, ctx in r10;
 * here r11/r8); inline u8 getters, a (u8) cast and a goto form did not produce it. (2) loop induction base: the
 * target walks ids (+0x18, share at +0x20 off it), here share (+0x38, ids at -0x20); pointer and slot-struct
 * loops did not flip it. (3) self in r31 vs r30 follows from (2). (4) the zero relocation shows as the w5c
 * static (0x420) instead of g_ts4_event_value; unknown whether the checker accepts it once the rest matches. */
/* Swan blend block: emit the current range with cross-fade to the neighbours (Swing_DLL.xex 0x886D53F0,
 * 0x1a0 bytes). When blending is on (+0x60) and the context is not frozen (+0x50 -> +0x555), the position
 * v[0] is turned into a 0..1 distance from the current record's centre (+0x1c) toward its low (+0x20) or
 * high (+0x24) edge. The current record id (+0x18) is always pushed with weight a; below full distance the
 * four neighbour ids (+0x18..) are pushed with weight (1 - k) * a * share (+0x38..) when above 0.01. */
static __inline float w5c_max(float a, float b) { return (a - b >= 0.0f) ? a : b; }
static __inline float w5c_min(float a, float b) { return (a - b >= 0.0f) ? b : a; }
typedef unsigned char u8;
typedef struct Q5f1cBlendRec { char pad0[0x18]; int id; float centre; float lo; float hi; } Q5f1cBlendRec;
typedef struct Q5f1cBlendCtx { char pad0[0x20]; void *sink; char pad24[0x531]; u8 frozen; } Q5f1cBlendCtx;
typedef struct Q5f1cBlend {
    char pad0[0x18];
    int ids[4];
    char pad28[0x10];
    float share[4];
    Q5f1cBlendRec *cur;
    char pad4c[4];
    Q5f1cBlendCtx *ctx;
    char pad54[0xc];
    u8 blending;
} Q5f1cBlend;
extern void ts4_push_tagged_element_88648020(void *sink, int id, float a, float *v, float b);

static __inline u8 q5f1c_frozen(Q5f1cBlendCtx *c) { return c->frozen; }
static __inline u8 q5f1c_frozen2(Q5f1cBlend *s) { return s->ctx->frozen; }
static __inline u8 q5f1c_blending(Q5f1cBlend *s) { return s->blending; }
typedef struct Q5f1cSlot { int id; char pad[0x1c]; float share; } Q5f1cSlot;
/*pE*/void ts4_swan_blend_emit_886D53F0(Q5f1cBlend *self, float *v, float a)
{
    if (self->blending && !self->ctx->frozen) {
        float x = v[0];
        float t, k;
        float buf[2];
        float g;
        int i;
        Q5f1cBlendRec *r = self->cur;
        if (x <= r->centre)
            t = (self->cur->centre - x) / (self->cur->centre - self->cur->lo);
        else
            t = (x - self->cur->centre) / (self->cur->hi - self->cur->centre);
        k = w5c_min(w5c_max(t, 0.0f), 1.0f);
        if (k == 1.0f) {
            ts4_push_tagged_element_88648020(self->ctx->sink, r->id, a, v, 0.0f);
            return;
        }
        ts4_push_tagged_element_88648020(self->ctx->sink, r->id, a, v, 0.0f);
        g = (1.0f - k) * a;
        buf[0] = 0.0f;
        buf[1] = 0.0f;
        for (i = 0; i < 4; ++i) {
            int id = self->ids[i];
            if (id != self->cur->id) {
                float w = self->share[i] * g;
                if (w > 0.01f)
                    ts4_push_tagged_element_88648020(self->ctx->sink, id, w, buf, 0.0f);
            }
        }
        return;
    }
    ts4_push_tagged_element_88648020(self->ctx->sink, self->cur->id, a, v, 0.0f);
}
