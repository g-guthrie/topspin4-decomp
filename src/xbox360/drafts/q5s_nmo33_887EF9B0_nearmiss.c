/* DRAFT near-miss 0x887EF9B0 (2 off): load handle record 0xA4F5EB6B into self (name/desc strings, ints, cfg flag, 0x238 value).
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_ld_read_887EF9B0=fn_887EF9B0 --flags /Oc
 * Blocker: at +0xc0 target schedules `lwz r9,0x2c(r30)` before `lis r11,lbl_88D45B1C`; we emit the lis first.
 * Tried (all 2 off unless noted): C++ build; local q = g->q (before/after the 1c8 store; 5 off when hoisted);
 * int-returning slot + (u8) cast (8 off); void* global + cast; char* offset 0x220; pointer-to-field store;
 * forceinline has() helper; forceinline string-assign helper; volatile global (size differs).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmLdH { u32 a, b, c; } NmLdH;
typedef struct NmLdStr { char *p; u32 n; } NmLdStr;
typedef struct NmLdRes {
    char pad[0x1c];
    int name_off;   /* +0x1c */
    u32 v20;        /* +0x20 */
    int desc_off;   /* +0x24 */
    u32 v28;        /* +0x28 */
    u32 v2c;        /* +0x2c */
} NmLdRes;
typedef struct NmLdSelf {
    char pad[0x120];
    NmLdStr name;   /* +0x120 */
    char p128[4];
    u32 v12c;       /* +0x12c */
    char p130[0x80];
    NmLdStr desc;   /* +0x1b0 */
    char p1b8[0xc];
    u32 v1c4;       /* +0x1c4 */
    u32 v1c8;       /* +0x1c8 */
    char p1cc[0x68];
    u8 flag;        /* +0x234 */
    char p235[3];
    u32 v238;       /* +0x238 */
} NmLdSelf;
typedef struct NmLdQ NmLdQ;
typedef struct NmLdQVt { void *s[17]; u8 (*has)(NmLdQ *, const char *); } NmLdQVt;
struct NmLdQ { NmLdQVt *vt; };
typedef struct NmLdG { char pad[0x220]; NmLdQ *q; } NmLdG;
typedef struct NmLdPair { void *obj; u32 x; } NmLdPair;

extern void fn_88627EC0(void *object, NmLdH h);
extern NmLdRes *ts4_glue_handle_resolve_88923530(u32 pool, NmLdH h, u32 hash);
extern void ts4_assign_formatted_text(NmLdStr *dst, const char *src);
extern void ts4_string_assign_string_88150600(NmLdStr *dst, NmLdStr *src);
extern void ts4_destroy_owned_object(void *p);
extern NmLdPair *ts4_if_set_u32_off0_8862BE08(NmLdPair *out, const char *name);
extern u32 ts4_if_get_u32_off0_8816CE90(NmLdPair *p);
extern const char lbl_880C1320[];
extern const char lbl_880E4A70[];
extern const char lbl_880E4A8C[];
extern NmLdG *lbl_88D45B1C;

static __inline const char *nm_ld_rel(int *r, const char *def)
{
    return *r != -1 ? (const char *)r + *r : def;
}

void ts4_ld_read_887EF9B0(NmLdSelf *self, NmLdH h)
{
    NmLdRes *r;
    NmLdPair *p;
    fn_88627EC0(self, h);
    r = ts4_glue_handle_resolve_88923530(h.c, h, 0xA4F5EB6Bu);
    {
        NmLdStr t;
        ts4_assign_formatted_text(&t, nm_ld_rel(&r->name_off, lbl_880C1320));
        ts4_string_assign_string_88150600(&self->name, &t);
        ts4_destroy_owned_object(t.p);
    }
    self->v12c = r->v20;
    self->v1c4 = r->v28;
    {
        NmLdStr t;
        ts4_assign_formatted_text(&t, nm_ld_rel(&r->desc_off, lbl_880C1320));
        ts4_string_assign_string_88150600(&self->desc, &t);
        ts4_destroy_owned_object(t.p);
    }
    self->v1c8 = r->v2c;
    self->flag = lbl_88D45B1C->q->vt->has(lbl_88D45B1C->q, lbl_880E4A70);
    {
        NmLdPair tmp;
        p = ts4_if_set_u32_off0_8862BE08(&tmp, lbl_880E4A8C);
        if (p->x == 0xFFFFFu)
            self->v238 = 1;
        else
            self->v238 = ts4_if_get_u32_off0_8816CE90(p);
    }
}
