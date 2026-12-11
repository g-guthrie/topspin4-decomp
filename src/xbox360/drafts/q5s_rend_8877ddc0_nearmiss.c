/* nearmiss: 12 off (LTCG /Oc, no context; perm_auto 127 candidates, best 12); 0x8877DDC0 copies a name record
 * into the owner's record. Blocker: after `bl ts4_glue_parse_hex_id_88864D78` the target reloads self->rec into r29
 * and stores r3 straight to +0x280 before `mr r3,r29`; every form tried (value local, direct member store,
 * inline setter, one-word struct result) either copies r3 to r7 first or loads self->rec twice. Scheduling of
 * the result store against the memset argument set-up; no source lever found. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Rec { char buf[0x100]; u32 id; u32 w104; u32 w108; char pad[0x278-0x10c]; u32 hash; u32 w27c; u32 parsed; u8 b284,b285,b286; } Rec;
typedef struct Src { u32 id; char pad[0x104]; char name[0x100]; } Src;
typedef struct Own { Rec *rec; } Own;
extern u32 ts4_glue_parse_hex_id_88864D78(const char *s);
extern void *ts4_memset(void *d, int c, u32 n);
extern void *ts4_copy_bytes(void *d, const void *s, u32 n);
void f(Own *self, Src *src)
{
    Rec *r = self->rec;
    u32 v;
    r->b286 = 1;
    r->hash = 0x6E60C1BF;
    r->w108 = 1;
    v = ts4_glue_parse_hex_id_88864D78(src->name);
    r = self->rec;
    r->parsed = v;
    ts4_memset(r->buf, 0, 0x100);
    ts4_copy_bytes(r->buf, src->name, 0x100);
    r->id = src->id;
}
