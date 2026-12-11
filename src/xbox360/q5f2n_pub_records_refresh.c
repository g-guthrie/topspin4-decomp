/*
 * Swing_DLL.xex 0x888FF5C0 (pub, 0x174): refreshes the 52-byte record table (service 0xAD0C7318)
 * for item `id` unless the publisher already holds it (self+0x1c caches id + 1).  Per record:
 * hidden = the record kind is not 0xDFA2AFF1 and the 0xD4F5FFCE lookup fails; enabled = the
 * record group equals the item's group; a record whose name is lbl_880D9C70 gets its mark set.
 * Then the two publisher arrays at +0x20 and +0x2c are resized.
 * Keep the fn_ name: d2e_script_number_arg_calls_88782F60.c calls it.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
int strcmp(const char *a, const char *b);
#ifdef _MSC_VER
#pragma intrinsic(strcmp)
#endif
typedef struct Q5f2nRrTab { int first; int n; } Q5f2nRrTab;
typedef struct Q5f2nRrRec {
    char pad00[0xc];
    int name_rel;   /* +0x0c self-relative, -1 = empty */
    char pad10[0x14];
    u32 group;      /* +0x24 */
    u32 kind;       /* +0x28 */
    u8 hidden;      /* +0x2c */
    char pad2d[2];
    u8 enabled;     /* +0x2f */
    u8 mark;        /* +0x30 */
    char pad31[3];
} Q5f2nRrRec;
typedef struct Q5f2nRrItem { char pad00[0xc]; u32 group; } Q5f2nRrItem;
typedef struct Q5f2nRrSelf { char pad00[0x1c]; int cached; char vec20[0xc]; char vec2c[0xc]; } Q5f2nRrSelf;
extern void *lbl_88D459D4;
extern const char lbl_880C1320[];
extern const char lbl_880D9C70[];
extern Q5f2nRrItem *ts4_hash_find_c7f47320_888E3848(int id);
extern Q5f2nRrTab *fn_888EC5F8(void);
extern u8 ts4_rules_pad_has_pair_8886CC78(void *db, int id, u32 kind, u32 key);
extern void fn_881705B0(void *vec, int n);

static __forceinline Q5f2nRrRec *q5f2n_rr_begin(Q5f2nRrTab *t)
{ Q5f2nRrRec *p = 0; if (t->first != -1) p = (Q5f2nRrRec *)((char *)t + t->first); return p; }
static __forceinline Q5f2nRrRec *q5f2n_rr_end(Q5f2nRrTab *t)
{ Q5f2nRrRec *p = 0; if (t->first != -1) p = (Q5f2nRrRec *)((char *)t + t->first) + t->n; return p; }
static __forceinline const char *q5f2n_rr_name(const Q5f2nRrRec *r)
{ const int *rel = &r->name_rel; return *rel != -1 ? (const char *)rel + *rel : lbl_880C1320; }

void fn_888FF5C0(Q5f2nRrSelf *self, int id)
{
    u32 group;
    Q5f2nRrTab *recs;
    Q5f2nRrRec *r, *rend;
    if (self->cached != 0 && self->cached == id + 1)
        return;
    self->cached = id + 1;
    group = ts4_hash_find_c7f47320_888E3848(id)->group;
    recs = fn_888EC5F8();
    if (recs != 0) {
        rend = q5f2n_rr_end(recs);
        for (r = q5f2n_rr_begin(recs); r != rend; r++) {
            if (r->kind != 0xDFA2AFF1 && !ts4_rules_pad_has_pair_8886CC78(lbl_88D459D4, id, r->kind, 0xD4F5FFCE))
                r->hidden = 1;
            else
                r->hidden = 0;
            r->enabled = group == r->group;
            if (strcmp(lbl_880D9C70, q5f2n_rr_name(r)) == 0)
                r->mark = 1;
        }
    }
    fn_881705B0(self->vec20, 8);
    fn_881705B0(self->vec2c, 0x28);
}
