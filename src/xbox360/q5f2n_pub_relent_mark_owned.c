/*
 * Swing_DLL.xex 0x888F08A0 (pub, 0x13c): clears the flag byte of every 28-byte entry of the
 * 0x9B6E0EFE table, then for each 52-byte record of the 0xAD0C7318 table that is enabled, not
 * hidden and owned by `owner`, sets the flag of the first entry whose key equals the record's key.
 * Keep the fn_ name: d2e_script_number_arg_calls_88782F60.c calls it.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2nRelTab { int first; int n; } Q5f2nRelTab;
typedef struct Q5f2nRelEnt28 { u32 key; char pad04[0x14]; u8 flag; char pad19[3]; } Q5f2nRelEnt28;
typedef struct Q5f2nRelRec52 {
    char pad00[0x10];
    u32 owner;      /* +0x10 */
    char pad14[0xc];
    u32 key;        /* +0x20 */
    char pad24[8];
    u8 hidden;      /* +0x2c */
    char pad2d[2];
    u8 enabled;     /* +0x2f */
    char pad30[4];
} Q5f2nRelRec52;
extern Q5f2nRelTab *fn_888EC5F8(void);
extern Q5f2nRelTab *fn_888EC548(void);

static __forceinline Q5f2nRelEnt28 *q5f2n_ent_begin(Q5f2nRelTab *t)
{ Q5f2nRelEnt28 *p = 0; if (t->first != -1) p = (Q5f2nRelEnt28 *)((char *)t + t->first); return p; }
static __forceinline Q5f2nRelEnt28 *q5f2n_ent_end(Q5f2nRelTab *t)
{ Q5f2nRelEnt28 *p = 0; if (t->first != -1) p = (Q5f2nRelEnt28 *)((char *)t + t->first) + t->n; return p; }
static __forceinline Q5f2nRelRec52 *q5f2n_rec_begin(Q5f2nRelTab *t)
{ Q5f2nRelRec52 *p = 0; if (t->first != -1) p = (Q5f2nRelRec52 *)((char *)t + t->first); return p; }
static __forceinline Q5f2nRelRec52 *q5f2n_rec_end(Q5f2nRelTab *t)
{ Q5f2nRelRec52 *p = 0; if (t->first != -1) p = (Q5f2nRelRec52 *)((char *)t + t->first) + t->n; return p; }

void fn_888F08A0(u32 owner)
{
    Q5f2nRelTab *recs = fn_888EC5F8();
    Q5f2nRelTab *ents = fn_888EC548();
    Q5f2nRelEnt28 *e, *eend;
    Q5f2nRelRec52 *r, *rend;
    int i;
    if (recs == 0 || ents == 0)
        return;
    eend = q5f2n_ent_end(ents);
    for (e = q5f2n_ent_begin(ents); e != eend; e++)
        e->flag = 0;
    rend = q5f2n_rec_end(recs);
    for (r = q5f2n_rec_begin(recs); r != rend; r++) {
        if (r->enabled && !r->hidden && owner == r->owner) {
            for (i = 0; i < ents->n; i++) {
                Q5f2nRelEnt28 *x = (Q5f2nRelEnt28 *)((char *)ents + ents->first + i * 28);
                if (x->key == r->key) { x->flag = 1; break; }
            }
        }
    }
}
