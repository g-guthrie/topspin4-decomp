/* Resolve resource 0xA4F5EB6B, copy both relative strings, and read
 * the configuration flag and optional value. On Xbox the string and
 * lookup handle each occupy three words. Both callees write word 3. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmLdH { u32 a, b, c; } NmLdH;
typedef struct NmLdStr { char *p, *last, *end; } NmLdStr;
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
    u32 v12c;       /* +0x12c */
    char p130[0x80];
    NmLdStr desc;   /* +0x1b0 */
    char p1bc[8];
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
typedef struct NmLdHandle { void *obj; u32 index, offset; } NmLdHandle;

extern void fn_88627EC0(void *object, NmLdH h);
extern NmLdRes *ts4_glue_handle_resolve_88923530(u32 pool, NmLdH h, u32 hash);
extern NmLdStr *ts4_assign_formatted_text(NmLdStr *dst, const char *src);
extern NmLdStr *ts4_string_assign_string_88150600(NmLdStr *dst, const NmLdStr *src);
extern void ts4_destroy_owned_object(void *p);
extern NmLdHandle *ts4_if_set_u32_off0_8862BE08(NmLdHandle *out, const char *name);
extern u32 ts4_if_get_u32_off0_8816CE90(NmLdHandle *p);
extern const char lbl_880C1320[];
extern const char lbl_880E4A70[];
extern const char lbl_880E4A8C[];
extern NmLdG *lbl_88D45B1C;

static __inline const char *nm_ld_rel(int *r, const char *def)
{
    return *r != -1 ? (const char *)r + *r : def;
}

void ts4_read_resource_887EF9B0(NmLdSelf *self, NmLdH h)
{
    NmLdRes *r;
    NmLdHandle *p;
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
        NmLdHandle tmp;
        p = ts4_if_set_u32_off0_8862BE08(&tmp, lbl_880E4A8C);
        if (p->index == 0xFFFFFu)
            self->v238 = 1;
        else
            self->v238 = ts4_if_get_u32_off0_8816CE90(p);
    }
}
