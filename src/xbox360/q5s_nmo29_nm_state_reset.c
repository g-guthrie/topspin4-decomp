/*
 * 0x887C7EE0: reset of a state record: clears the six leading words, the +0x50..+0x5c words, the
 * +0xa4/+0xa8 words and the +0x4c half, sets the +0x60 flag byte, sets +0x28/+0x2c to 1.0f and
 * +0x30/+0x44/+0x48 to 0.0f. No other source calls it by its fn_ name.
 * 0x887C85E0: constructor of the owner that embeds that record at +0x1c: base ctor fn_88617D88, vtable
 * lbl_880EA6C0, then the reset inlined. fn_ name kept: fi_accessor_thunks_00.c and fj_small_a.c call
 * fn_887C85E0.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_state_reset.c
 *          ts4_state_reset_887C7EE0=0x887C7EE0 fn_887C85E0=0x887C85E0 --flags /Oc
 *          --context src/xbox360/pp1_pool_primer.c   -> MATCH, MATCH (ltcg)
 * Shape: 0.0f is a named file-scope static (the target's g_ts4_event_value reloc is accepted); 1.0f is a
 * literal placed at pool +0 by the pool primer context. A literal 0.0f takes a fresh pool slot (16 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CiObj {
    u32 w00, w04, w08, w0c, w10, w14;  /* 0x00 */
    u8 pad18[0x28 - 0x18];
    float f28, f2c, f30;                /* 0x28 */
    u8 pad34[0x44 - 0x34];
    float f44, f48;                     /* 0x44 */
    unsigned short h4c;                 /* 0x4c */
    u8 pad4e[2];
    u32 w50, w54, w58, w5c;             /* 0x50 */
    u8 b60;                             /* 0x60 */
    u8 pad61[0xa4 - 0x61];
    u32 wa4, wa8;                       /* 0xa4 */
} Q5sNmo29CiObj;

static const float q5s_nmo29_ci_zero = 0.0f;

void ts4_state_reset_887C7EE0(Q5sNmo29CiObj *o)
{
    o->w00 = 0;
    o->w04 = 0;
    o->w08 = 0;
    o->w0c = 0;
    o->w10 = 0;
    o->w14 = 0;
    o->f44 = q5s_nmo29_ci_zero;
    o->f48 = q5s_nmo29_ci_zero;
    o->f28 = 1.0f;
    o->f2c = 1.0f;
    o->wa8 = 0;
    o->f30 = q5s_nmo29_ci_zero;
    o->w54 = 0;
    o->w58 = 0;
    o->w5c = 0;
    o->b60 = 1;
    o->h4c = 0;
    o->w50 = 0;
    o->wa4 = 0;
}

typedef struct Q5sNmo29CiOwner { const void *vt; u8 pad04[0x1c - 4]; Q5sNmo29CiObj state; } Q5sNmo29CiOwner;
extern const void *lbl_880EA6C0[];
extern void fn_88617D88(void *self);

Q5sNmo29CiOwner *fn_887C85E0(Q5sNmo29CiOwner *self)
{
    fn_88617D88(self);
    self->vt = lbl_880EA6C0;
    ts4_state_reset_887C7EE0(&self->state);
    return self;
}
