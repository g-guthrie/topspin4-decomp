/* Swing_DLL.xex 0x887EE4B0 (0xec, LTCG /Oc): constructor of a singleton object: base ctor fn_88617D88, clears +0x1c, vtable lbl_880E4CC0, two pooled strings (+0x120, +0x1b0) with +0x12c = 1, clears +0x1bc..+0x1d8, two sub-objects built by ts4_call_seq_fn_88617D88_8892AFF0 (+0x1dc, +0x2b0) around fn_8861E530(+0x23c), clears +0x230/+0x234/+0x238/+0x304, publishes self in lbl_88D45A10 and copies the default name lbl_880C1320 into the 0x100-byte buffer at +0x20 (at most 0xff chars, NUL-terminated, inline copy loop). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34EcStr { u32 w[2]; } Q5sNmo34EcStr;
typedef struct Q5sNmo34EcSub { u32 w[0x54 / 4]; } Q5sNmo34EcSub;
typedef struct Q5sNmo34EcSelf {
    const void *vt;             /* 0x000 */
    u8 pad04[0x1c - 4];
    u32 f1c;                    /* 0x01c */
    char name[0x100];           /* 0x020 */
    Q5sNmo34EcStr s120;         /* 0x120 */
    u32 pad128;
    u32 f12c;                   /* 0x12c */
    u8 pad130[0x1b0 - 0x130];
    Q5sNmo34EcStr s1b0;         /* 0x1b0 */
    u32 pad1b8;
    u32 f1bc, f1c0, f1c4, f1c8; /* 0x1bc */
    u32 pad1cc;
    u32 f1d0, f1d4, f1d8;       /* 0x1d0 */
    Q5sNmo34EcSub sub1dc;       /* 0x1dc */
    u32 f230;                   /* 0x230 */
    u8 b234;                    /* 0x234 */
    u8 pad235[3];
    u32 f238;                   /* 0x238 */
    u8 x23c[0x2b0 - 0x23c];     /* 0x23c */
    Q5sNmo34EcSub sub2b0;       /* 0x2b0 */
    u8 b304;                    /* 0x304 */
} Q5sNmo34EcSelf;
extern const void *lbl_880E4CC0[];
extern const char lbl_880C1320[];
extern Q5sNmo34EcSelf *lbl_88D45A10;
extern void fn_88617D88(void *self);
extern void ts4_pool_str8_ctor_8816D1A8(Q5sNmo34EcStr *s);
extern void ts4_call_seq_fn_88617D88_8892AFF0(Q5sNmo34EcSub *s);
extern void fn_8861E530(void *p);
static __inline void q5s_nmo34_ec_copy(char *d, const char *s, u32 n)
{
    char *e = d + n;
    while (d != e && *s) *d++ = *s++;
    *d = 0;
}
Q5sNmo34EcSelf *ts4_named_singleton_ctor_887EE4B0(Q5sNmo34EcSelf *self)
{
    fn_88617D88(self);
    self->f1c = 0;
    self->vt = lbl_880E4CC0;
    ts4_pool_str8_ctor_8816D1A8(&self->s120);
    self->f12c = 1;
    ts4_pool_str8_ctor_8816D1A8(&self->s1b0);
    self->f1bc = 0;
    self->f1c0 = 0;
    self->f1c4 = 0;
    self->f1c8 = 0;
    self->f1d0 = 0;
    self->f1d4 = 0;
    self->f1d8 = 0;
    ts4_call_seq_fn_88617D88_8892AFF0(&self->sub1dc);
    self->f230 = 0;
    self->b234 = 0;
    self->f238 = 0;
    fn_8861E530(self->x23c);
    ts4_call_seq_fn_88617D88_8892AFF0(&self->sub2b0);
    self->b304 = 0;
    lbl_88D45A10 = self;
    q5s_nmo34_ec_copy(self->name, lbl_880C1320, 0xff);
    return self;
}
