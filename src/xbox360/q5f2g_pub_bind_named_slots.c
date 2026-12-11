/* Swing_DLL.xex 0x888E64B8 (0x1C8 bytes): resolves the descriptor's own name to a resource (+0x64), then for
 * up to 2 name entries (4 when the session mode hash is 0xDD4BF7D9 or its alt is 0xFB595DB2) resolves the
 * 0xBF5A86A3 and 0xD00AFAA7 views of each named handle into the slot and flags the slot when the matching
 * session row's entry kind is not 0xC4A7567B. Plain route. The flag needs the if/else form (the direct
 * comparison assignment reuses r11 for the result). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Triple { u32 a, b, c; } Triple;
typedef struct Handle16 { u32 a, b, c, d; } Handle16;
typedef struct Slot { u32 first; u32 second; char p8[0x1c]; u8 flag; char p25[0xb]; } Slot;
typedef struct Row { char p0[0x10]; u32 id; char p14[0xc]; } Row;
typedef struct Found { char p0[0x24]; u32 kind; } Found;
typedef struct Globals { char p0[0x214]; int rows_rel; char p218[0x14]; u32 f22c; char p230[8]; u32 f238; char p23c[0x1184]; char f13c0[4]; } Globals;
typedef struct Self { char p0[0x64]; u32 f64; char p68[4]; Slot slots[4]; char p12c[0x28]; Globals *g; } Self;
typedef struct Desc { int names_rel; int count; char p8[4]; int name_rel; } Desc;
extern char lbl_880C1320[];
void ts4_if_set_u32_off0_8862C0E8(void *out, const char *s);
Triple *ts4_handle_forward_88610A48(Triple *out, Triple *h, u32 *key);
u32 ts4_glue_handle_resolve_alt_88923458(u32 owner, Triple v, u32 size);
Found *ts4_find_entry_by_alt_id_88866C30(u32 id, void *tbl);

static __inline const char *rel_str(int *p)
{
    const char *s;
    if (*p != -1)
        s = (char *)p + *p;
    else
        s = lbl_880C1320;
    return s;
}
static __inline int *desc_begin(Desc *d)
{
    int *p = 0;
    if (d->names_rel != -1)
        p = (int *)((char *)d + d->names_rel);
    return p;
}
static __inline int *desc_end(Desc *d)
{
    int *p = 0;
    if (d->names_rel != -1)
        p = (int *)((char *)d + d->names_rel) + d->count;
    return p;
}
static __inline Row *rows(int *p, u32 i) { return (Row *)((char *)p + (i * 0x20 + *p)); }

void ts4_pub_bind_named_slots_888E64B8(Self *self, Desc *d)
{
    Triple t;
    Triple h;
    Triple t2;
    u32 k1, k2;
    int *it, *end;
    u32 i, n;
    Slot *slot;
    Globals *g;
    Found *r;

    ts4_if_set_u32_off0_8862C0E8(&t, rel_str(&d->name_rel));
    self->f64 = ts4_glue_handle_resolve_alt_88923458(t.c, t, 0xc);
    end = desc_end(d);
    i = 0;
    n = 2;
    g = self->g;
    if (g->f22c == 0xDD4BF7D9u || g->f238 == 0xFB595DB2u)
        n = 4;
    for (it = desc_begin(d); end != it; it++, i++) {
        if (n <= i)
            break;
        slot = &self->slots[i];
        ts4_if_set_u32_off0_8862C0E8(&h, rel_str(it));
        k1 = 0xBF5A86A3u;
        ts4_handle_forward_88610A48(&t, &h, &k1);
        slot->first = ts4_glue_handle_resolve_alt_88923458(t.c, t, 0xc);
        k2 = 0xD00AFAA7u;
        ts4_handle_forward_88610A48(&t2, &h, &k2);
        slot->second = ts4_glue_handle_resolve_alt_88923458(t2.c, t2, 0xc);
        slot->flag = 0;
        g = self->g;
        r = ts4_find_entry_by_alt_id_88866C30(rows(&g->rows_rel, i)->id, g->f13c0);
        if (r != 0) {
            if (0xC4A7567Bu != r->kind)
                slot->flag = 1;
            else
                slot->flag = 0;
        }
    }
}
