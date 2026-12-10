/* nearmiss: 2 off (perm best 2 after 402 candidates); 0x887DAC00 for each kind id in the TSU data's self-relative array (+0x118): build a one-condition list {0x2DE0BCE2, kind} (887D93F0) and filter self's items (+4) with it (881BBC78), freeing the result. Remaining: adjacent swap at +0x88, target 'addi r3,r1,0x58; stw r31,0x68(r1)' (conds address before the first out-vector zero store), ours the reverse. Needed for the rest: begin/end inlines called on &g->data->kinds directly (gives the rel reload), early return + do/while with the key stored after the empty test. Tried: init order/decl order swaps, initializers, inline init helper, nested scope, distinct struct types, C++ (ctor structs), LTCG with/without /Oc, for-loop forms. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct RelArr { int rel; int count; } RelArr;
typedef struct Data { char pad[0x118]; RelArr kinds; } Data;
typedef struct Notif { char pad[0xa8]; Data *data; } Notif;
typedef struct Vec3p { void *first; void *last; void *end; } Vec3p;
typedef struct Self { u32 w0; Vec3p items; } Self;
extern Notif *g_ts4_tsu_notification_object;
extern void *lbl_88D45A14;
extern void fn_887D93F0(Vec3p *v, const u32 *key, const u32 *fkey, u8 flag);
extern int ts4_glue_filter_items_881BBC78(void *self, Vec3p *out, Vec3p *items, void *conds);
extern void ts4_destroy_owned_object(void *p);
extern void fn_887DA2B8(Vec3p *v);

static __forceinline u32 *rel_begin(RelArr *a) { u32 *p = 0; if (a->rel != -1) p = (u32 *)((char *)a + a->rel); return p; }
static __forceinline u32 *rel_end(RelArr *a) { u32 *p = 0; if (a->rel != -1) p = (u32 *)((char *)a + (a->count * 4 + a->rel)); return p; }
void f(Self *self)
{
    u32 *it, *end;
    u32 key;
    it = rel_begin(&g_ts4_tsu_notification_object->data->kinds);
    end = rel_end(&g_ts4_tsu_notification_object->data->kinds);
    if (it == end) return;
    key = 0x2DE0BCE2;
    do {
        Vec3p conds;
        Vec3p out;
        conds.first = 0; conds.last = 0; conds.end = 0;
        out.first = 0; out.last = 0; out.end = 0;
        fn_887D93F0(&conds, &key, it, 0);
        ts4_glue_filter_items_881BBC78(lbl_88D45A14, &out, &self->items, &conds);
        if (out.first != 0) ts4_destroy_owned_object(out.first);
        fn_887DA2B8(&conds);
        ++it;
    } while (it != end);
}
