/* nmo4 2026-12-02: f MATCHED in src/xbox360/q5s_nmo4_nm_slot_table_put.c (plain /Oc; LTCG + pp1 too): u8 *pu = &cur->used taken before the a store, *pu = 1 between a and b (lever N). Pointer store before a: 2. */
/* nearmiss: 2 off (f=0x88869008, plain route); blocker: store schedule of the found slot. Target: li 1; stw a; stb used; stw b..e. Every position of "used = 1" among the five stores, bool (C++), a 5-word struct copy, an inline setter and a 363-candidate perm_auto run all give stw a; stw b; stb used. g (0x888692D0) of this file matched and lives in q5s_rules_xdata_lookup.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct H12 { u32 a, b, c; } H12;
typedef struct Hdr { int offset; int count; } Hdr;
typedef struct E20 { char pad[0x1c]; u8 used; char pad2[3]; } E20;
typedef struct E18 { u32 a, b, c, d, e; u8 used; char pad[3]; } E18;
typedef struct Tbl { Hdr first; u32 pad; Hdr second; } Tbl;
extern void *lbl_88D458F0;
extern Tbl *ts4_hash_find_881AB900(void *table, u32 hash, H12 h);

void f(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    H12 h;
    Tbl *t;
    Hdr *s;
    E18 *end;
    E18 *cur;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = ts4_hash_find_881AB900(lbl_88D458F0, 0x5621DE55, h);
    if (t) {
        s = &t->second;
        end = 0;
        if (s->offset != -1)
            end = (E18 *)((char *)s + s->offset) + s->count;
        cur = 0;
        if (s->offset != -1)
            cur = (E18 *)((char *)s + s->offset);
        for (; cur != end; cur++) {
            if (!cur->used) {
                cur->a = a;
                cur->used = 1;
                cur->b = b;
                cur->c = c;
                cur->d = d;
                cur->e = e;
                return;
            }
        }
    }
}

void g(void)
{
    H12 h;
    Tbl *t;
    Hdr *s;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = ts4_hash_find_881AB900(lbl_88D458F0, 0x5621DE55, h);
    if (t) {
        {
            E20 *end;
            E20 *cur;
            s = &t->first;
            end = 0;
            if (s->offset != -1)
                end = (E20 *)((char *)s + s->offset) + s->count;
            cur = 0;
            if (s->offset != -1)
                cur = (E20 *)((char *)s + s->offset);
            for (; cur != end; cur++)
                cur->used = 0;
        }
        {
            E18 *end;
            E18 *cur;
            s = &t->second;
            end = 0;
            if (s->offset != -1)
                end = (E18 *)((char *)s + s->offset) + s->count;
            cur = 0;
            if (s->offset != -1)
                cur = (E18 *)((char *)s + s->offset);
            for (; cur != end; cur++)
                cur->used = 0;
        }
    }
}
