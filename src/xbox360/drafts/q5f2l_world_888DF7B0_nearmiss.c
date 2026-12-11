/* nearmiss: 9 off (perm best 9); register numbering in the last segment only. Target materialises the
 * loop count (li r10,4) and the array cursor (addi r11,r31,0x54) early and numbers the constants base
 * and the -1 as r7/r6 the other way round. LTCG route:
 *   tools/fn_check_ltcg.py <this> fn_888DF7B0=0x888DF7B0 --flags /Oc
 *     --context 'flags(/Ob1):src/xbox360/q5s_nmo11_nm_pool_str_ctors.c' --include ts4_pool_str8_ctor_8816D1A8
 * (no pool primer; float zero is the 0.0f literal).
 * Swing_DLL.xex 0x888DF7B0 (world): large object constructor. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct H12 { u32 node, offset, extra; } H12;
typedef struct Str { char *a, *b, *c; } Str;
typedef struct Flags { u8 b0, b1, b2, b3; float f[6]; } Flags;
typedef struct Obj {
    H12 h0;            /* 0x00 */
    u32 wc[4];         /* 0x0c */
    H12 h1c;           /* 0x1c */
    u32 a28[4];        /* 0x28 */
    u32 a38[4];        /* 0x38 */
    u32 w48[4];        /* 0x48 */
    u32 a58[4];        /* 0x58 */
    H12 h68;           /* 0x68 */
    Str s74, s80, s8c; /* 0x74 */
    Flags fl;          /* 0x98 */
    H12 hb4;           /* 0xb4 */
    u32 wc0, wc4, wc8; /* 0xc0 */
    Str scc;           /* 0xcc */
    u32 wd8;           /* 0xd8 */
    int wdc;           /* 0xdc */
    u8 be0, be1;       /* 0xe0 */
    float fe4, fe8;    /* 0xe4 */
    u32 wec;           /* 0xec */
    u8 bf0;            /* 0xf0 */
} Obj;
extern void ts4_pool_str8_ctor_8816D1A8(Str *s);
extern float g_ts4_event_value;
extern float g_ts4_script_constants[];
static __inline void h12_null(H12 *h) { h->node = 0; h->extra = 0; h->offset = 0xfffff; }
static __inline void flags_init(Flags *f) { f->b0 = 0; f->b2 = 0; f->b1 = 1; f->b3 = 0;
  { float z = 0.0f; f->f[0] = z; f->f[1] = z; f->f[2] = z; f->f[3] = z; f->f[4] = z; f->f[5] = z; } }
Obj *fn_888DF7B0(Obj *o)
{
    int i;
    h12_null(&o->h0);
    h12_null(&o->h1c);
    h12_null(&o->h68);
    ts4_pool_str8_ctor_8816D1A8(&o->s74);
    ts4_pool_str8_ctor_8816D1A8(&o->s80);
    ts4_pool_str8_ctor_8816D1A8(&o->s8c);
    flags_init(&o->fl);
    h12_null(&o->hb4);
    ts4_pool_str8_ctor_8816D1A8(&o->scc);
    o->be0 = 0;
    o->be1 = 0;
    o->fe4 = g_ts4_script_constants[0x2ac / 4];
    o->fe8 = g_ts4_script_constants[0];
    o->wdc = -1;
    o->wec = 0;
    o->bf0 = 0;
    o->wc[0] = 0;
    o->wc[1] = 0;
    o->wc[2] = 0;
    o->wc[3] = 0;
    for (i = 0; i < 4; i++) {
        o->a28[i] = 0;
        o->a38[i] = 0;
        o->a58[i] = 0;
    }
    o->wc4 = 0;
    o->wd8 = 0;
    return o;
}
