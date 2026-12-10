/* Swing_DLL.xex 0x88206FD0 (eng): look a name up in a sorted name table (ts4_names_bsearch_88206EA0) and
 * fill OUT from its record. The record follows the name (length byte, text, NUL, padded to an even
 * offset): u16 length + wide text, a byte index into the 0x30-byte resource table at +0x10 (0xFF = none)
 * and four bytes. OUT gets the wide string, the named object of the resource (through the registry
 * lbl_88D41FC4) and the four bytes; returns 1. Unknown names give an empty string, no object and 1.0f,
 * and return 0. Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f1sNmStr { u16 *p; } Q5f1sNmStr;
typedef struct Q5f1sNmRes { u32 w00; char name[0x2c]; } Q5f1sNmRes;
typedef struct Q5f1sNames {
    u8 pad_00[0x10];
    Q5f1sNmRes *res;           /* +0x10 */
    int count;                 /* +0x14 */
    u32 *offs;                 /* +0x18 */
    char *base;                /* +0x1C */
} Q5f1sNames;
typedef struct Q5f1sNmRgba { u8 b[4]; } Q5f1sNmRgba;
typedef struct Q5f1sNmOut {
    Q5f1sNmStr text;           /* +0x00 */
    void *obj;                 /* +0x04 */
    union { float f; Q5f1sNmRgba c; } v; /* +0x08 */
} Q5f1sNmOut;

extern void *lbl_88D3E414;
extern void *lbl_88D41FC4;
extern const u16 lbl_880C1320[];
extern const float g_ts4_script_constants[];
extern int ts4_names_bsearch_88206EA0(Q5f1sNames *o, const char *key);
extern Q5f1sNmStr *ts4_if_get_u32_lbl_88D3E414_8819ABC8(Q5f1sNmStr *s, const u16 *src);
extern Q5f1sNmStr *ts4_if_call_seq_u32_off0_8819C190(Q5f1sNmStr *dst, const Q5f1sNmStr *src);
extern void ts4_call_seq_u32_off0_8819AD80(Q5f1sNmStr *s);
extern void *fn_8819A9D8(void);
extern Q5f1sNmStr *fn_8819C128(Q5f1sNmStr *s, const u16 *src, int n, void *m);
extern Q5f1sNmStr *ts4_assign_text_from_c_string(Q5f1sNmStr *s, const char *src);
extern void *ts4_named_object_get_881EB668(void *owner, Q5f1sNmStr *name);


u32 ts4_names_lookup_record_88206FD0(Q5f1sNames *self, const char **key, Q5f1sNmOut *out)
{
    int pad0 = 0; /* dead local: fixes the operand order of the indexed offset load */
    Q5f1sNmStr tmp;
    u8 *p;
    u16 len;
    u8 idx;
    void *mgr;
    void *obj;
    int i = ts4_names_bsearch_88206EA0(self, *key);
    (void)pad0;
    if (i == -1) {
        ts4_if_call_seq_u32_off0_8819C190(&out->text, ts4_if_get_u32_lbl_88D3E414_8819ABC8(&tmp, lbl_880C1320));
        ts4_call_seq_u32_off0_8819AD80(&tmp);
        out->obj = 0;
        out->v.f = 1.0f;
        return 0;
    }
    p = (u8 *)(self->base + self->offs[i]);
    p = p + *p + 2;
    if ((u32)(p - (u8 *)self->base) & 1)
        p++;
    len = *(u16 *)p;
    p += 2;
    mgr = lbl_88D3E414;
    if (mgr == 0)
        mgr = fn_8819A9D8();
    fn_8819C128(&tmp, (const u16 *)p, len, mgr);
    ts4_if_call_seq_u32_off0_8819C190(&out->text, &tmp);
    ts4_call_seq_u32_off0_8819AD80(&tmp);
    p += len * 2;
    idx = *p;
    ++p;
    if (idx != 0xff && self->res[idx].name[0] != 0) {
        void *owner = lbl_88D41FC4;
        obj = ts4_named_object_get_881EB668(owner, ts4_assign_text_from_c_string(&tmp, self->res[idx].name));
    } else {
        obj = 0;
    }
    out->obj = obj;
    /* the color is read behind a second increment: plain p[0..3] folds the +1 into the offsets */
    p++;
    out->v.c.b[0] = p[-1];
    out->v.c.b[1] = p[0];
    out->v.c.b[2] = p[1];
    out->v.c.b[3] = p[2];
    return 1;
}
